/* GStreamer
 * Copyright (C) 2024 GStreamer developers
 *
 * gsttestsink.h:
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

#ifndef __GST_TEST_SINK_H__
#define __GST_TEST_SINK_H__

#include <gst/gst.h>
#include <gst/base/gstbasesink.h>

G_BEGIN_DECLS

#define GST_TYPE_TEST_SINK \
  (gst_test_sink_get_type())
#define GST_TEST_SINK(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj),GST_TYPE_TEST_SINK,GstTestSink))
#define GST_TEST_SINK_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST((klass),GST_TYPE_TEST_SINK,GstTestSinkClass))
#define GST_IS_TEST_SINK(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj),GST_TYPE_TEST_SINK))
#define GST_IS_TEST_SINK_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE((klass),GST_TYPE_TEST_SINK))
#define GST_TEST_SINK_CAST(obj) ((GstTestSink *)obj)

typedef struct _GstTestSink GstTestSink;
typedef struct _GstTestSinkClass GstTestSinkClass;

/**
 * GstTestSink:
 *
 * The opaque #GstTestSink data structure.
 */
struct _GstTestSink {
  GstBaseSink     element;

  gint64          expected_length;
  gint64          length;
  gint64          allowed_length_deviation;
};

struct _GstTestSinkClass {
  GstBaseSinkClass parent_class;
};

G_GNUC_INTERNAL GType gst_test_sink_get_type (void);

G_END_DECLS

#endif /* __GST_TEST_SINK_H__ */
