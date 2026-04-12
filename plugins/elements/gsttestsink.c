/* GStreamer
 * Copyright (C) 2024 GStreamer developers
 *
 * gsttestsink.c:
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin St, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */
/**
 * SECTION:element-testsink
 * @title: testsink
 *
 * Test sink element that tracks stream length and validates it against
 * expected values. Useful for testing pipelines where the output length
 * may vary slightly between runs (e.g. when using encoders).
 *
 * The element tracks the total number of bytes received (the "length"
 * property). When "expected-length" is set to a non-negative value, the
 * element will post an error at EOS if the actual length deviates from
 * the expected length by more than the "allowed-length-deviation".
 *
 * ## Example launch line
 * |[
 * gst-launch-1.0 videotestsrc num-buffers=10 ! video/x-raw,width=640,height=480,framerate=30/1 ! x264enc tune=zerolatency speed-preset=ultrafast ! testsink expected-length=10000 allowed-length-deviation=500
 * ]| Encode 10 video frames and verify the output length is approximately 10000 bytes (±500).
 */

#ifdef HAVE_CONFIG_H
#  include "config.h"
#endif

#include "gsttestsink.h"
#include "gstcoreelementselements.h"

static GstStaticPadTemplate sinktemplate = GST_STATIC_PAD_TEMPLATE ("sink",
    GST_PAD_SINK,
    GST_PAD_ALWAYS,
    GST_STATIC_CAPS_ANY);

GST_DEBUG_CATEGORY_STATIC (gst_test_sink_debug);
#define GST_CAT_DEFAULT gst_test_sink_debug

#define DEFAULT_EXPECTED_LENGTH  -1
#define DEFAULT_ALLOWED_LENGTH_DEVIATION 0

enum
{
  PROP_0,
  PROP_EXPECTED_LENGTH,
  PROP_LENGTH,
  PROP_ALLOWED_LENGTH_DEVIATION,
};

#define _do_init \
    GST_DEBUG_CATEGORY_INIT (gst_test_sink_debug, "testsink", 0, "testsink element");
#define gst_test_sink_parent_class parent_class
GST_ELEMENT_REGISTER_DEFINE (testsink, "testsink", GST_RANK_NONE,
    GST_TYPE_TEST_SINK);
G_DEFINE_TYPE_WITH_CODE (GstTestSink, gst_test_sink, GST_TYPE_BASE_SINK,
    _do_init);

static void gst_test_sink_set_property (GObject * object, guint prop_id,
    const GValue * value, GParamSpec * pspec);
static void gst_test_sink_get_property (GObject * object, guint prop_id,
    GValue * value, GParamSpec * pspec);

static GstFlowReturn gst_test_sink_render (GstBaseSink * bsink,
    GstBuffer * buffer);
static gboolean gst_test_sink_event (GstBaseSink * bsink, GstEvent * event);
static GstStateChangeReturn gst_test_sink_change_state (GstElement * element,
    GstStateChange transition);

static void
gst_test_sink_class_init (GstTestSinkClass * klass)
{
  GObjectClass *gobject_class;
  GstElementClass *gstelement_class;
  GstBaseSinkClass *gstbase_sink_class;

  gobject_class = G_OBJECT_CLASS (klass);
  gstelement_class = GST_ELEMENT_CLASS (klass);
  gstbase_sink_class = GST_BASE_SINK_CLASS (klass);

  gobject_class->set_property = gst_test_sink_set_property;
  gobject_class->get_property = gst_test_sink_get_property;

  g_object_class_install_property (gobject_class, PROP_EXPECTED_LENGTH,
      g_param_spec_int64 ("expected-length", "Expected Length",
          "Expected length of stream in bytes (-1 = no check)",
          -1, G_MAXINT64, DEFAULT_EXPECTED_LENGTH,
          G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS));

  g_object_class_install_property (gobject_class, PROP_LENGTH,
      g_param_spec_int64 ("length", "Length",
          "Length of stream in bytes", 0, G_MAXINT64, 0,
          G_PARAM_READABLE | G_PARAM_STATIC_STRINGS));

  g_object_class_install_property (gobject_class, PROP_ALLOWED_LENGTH_DEVIATION,
      g_param_spec_int64 ("allowed-length-deviation",
          "Allowed Length Deviation",
          "Allowed deviation from expected length in bytes", 0, G_MAXINT64,
          DEFAULT_ALLOWED_LENGTH_DEVIATION,
          G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS));

  gst_element_class_set_static_metadata (gstelement_class,
      "Test sink",
      "Sink",
      "Test sink element that validates stream length",
      "GStreamer developers");

  gst_element_class_add_static_pad_template (gstelement_class, &sinktemplate);

  gstelement_class->change_state =
      GST_DEBUG_FUNCPTR (gst_test_sink_change_state);

  gstbase_sink_class->render = GST_DEBUG_FUNCPTR (gst_test_sink_render);
  gstbase_sink_class->event = GST_DEBUG_FUNCPTR (gst_test_sink_event);
}

static void
gst_test_sink_init (GstTestSink * testsink)
{
  testsink->expected_length = DEFAULT_EXPECTED_LENGTH;
  testsink->length = 0;
  testsink->allowed_length_deviation = DEFAULT_ALLOWED_LENGTH_DEVIATION;

  gst_base_sink_set_sync (GST_BASE_SINK (testsink), FALSE);
}

static void
gst_test_sink_set_property (GObject * object, guint prop_id,
    const GValue * value, GParamSpec * pspec)
{
  GstTestSink *sink = GST_TEST_SINK (object);

  switch (prop_id) {
    case PROP_EXPECTED_LENGTH:
      GST_OBJECT_LOCK (sink);
      sink->expected_length = g_value_get_int64 (value);
      GST_OBJECT_UNLOCK (sink);
      break;
    case PROP_ALLOWED_LENGTH_DEVIATION:
      GST_OBJECT_LOCK (sink);
      sink->allowed_length_deviation = g_value_get_int64 (value);
      GST_OBJECT_UNLOCK (sink);
      break;
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
      break;
  }
}

static void
gst_test_sink_get_property (GObject * object, guint prop_id, GValue * value,
    GParamSpec * pspec)
{
  GstTestSink *sink = GST_TEST_SINK (object);

  switch (prop_id) {
    case PROP_EXPECTED_LENGTH:
      GST_OBJECT_LOCK (sink);
      g_value_set_int64 (value, sink->expected_length);
      GST_OBJECT_UNLOCK (sink);
      break;
    case PROP_LENGTH:
      GST_OBJECT_LOCK (sink);
      g_value_set_int64 (value, sink->length);
      GST_OBJECT_UNLOCK (sink);
      break;
    case PROP_ALLOWED_LENGTH_DEVIATION:
      GST_OBJECT_LOCK (sink);
      g_value_set_int64 (value, sink->allowed_length_deviation);
      GST_OBJECT_UNLOCK (sink);
      break;
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
      break;
  }
}

static GstFlowReturn
gst_test_sink_render (GstBaseSink * bsink, GstBuffer * buf)
{
  GstTestSink *sink = GST_TEST_SINK_CAST (bsink);
  gsize buf_size;

  buf_size = gst_buffer_get_size (buf);

  GST_OBJECT_LOCK (sink);
  sink->length += buf_size;
  GST_OBJECT_UNLOCK (sink);

  GST_LOG_OBJECT (sink, "received buffer of %" G_GSIZE_FORMAT " bytes, "
      "total length: %" G_GINT64_FORMAT, buf_size, sink->length);

  return GST_FLOW_OK;
}

static gboolean
gst_test_sink_event (GstBaseSink * bsink, GstEvent * event)
{
  GstTestSink *sink = GST_TEST_SINK (bsink);

  if (GST_EVENT_TYPE (event) == GST_EVENT_EOS) {
    gint64 expected_length;
    gint64 allowed_deviation;
    gint64 length;

    GST_OBJECT_LOCK (sink);
    expected_length = sink->expected_length;
    allowed_deviation = sink->allowed_length_deviation;
    length = sink->length;
    GST_OBJECT_UNLOCK (sink);

    if (expected_length >= 0) {
      gint64 deviation;

      deviation = ABS (length - expected_length);

      if (deviation > allowed_deviation) {
        GST_ELEMENT_ERROR (sink, STREAM, FORMAT, (NULL),
            ("Stream length %" G_GINT64_FORMAT " deviates from expected "
                "length %" G_GINT64_FORMAT " by %" G_GINT64_FORMAT
                " bytes (allowed deviation: %" G_GINT64_FORMAT ")",
                length, expected_length, deviation, allowed_deviation));
      } else {
        GST_INFO_OBJECT (sink,
            "Stream length %" G_GINT64_FORMAT " is within allowed "
            "deviation of %" G_GINT64_FORMAT " from expected length %"
            G_GINT64_FORMAT, length, allowed_deviation, expected_length);
      }
    }
  }

  return GST_BASE_SINK_CLASS (parent_class)->event (bsink, event);
}

static GstStateChangeReturn
gst_test_sink_change_state (GstElement * element, GstStateChange transition)
{
  GstTestSink *sink = GST_TEST_SINK (element);

  switch (transition) {
    case GST_STATE_CHANGE_READY_TO_PAUSED:
      GST_OBJECT_LOCK (sink);
      sink->length = 0;
      GST_OBJECT_UNLOCK (sink);
      break;
    default:
      break;
  }

  return GST_ELEMENT_CLASS (parent_class)->change_state (element, transition);
}
