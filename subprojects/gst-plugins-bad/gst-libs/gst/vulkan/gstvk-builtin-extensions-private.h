/*
 * GStreamer
 * Copyright (C) 2015 Matthew Waters <matthew@centricular.com>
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

#ifndef __GST_VK_BUILTIN_EXTENSIONS_PRIVATE_H__
#define __GST_VK_BUILTIN_EXTENSIONS_PRIVATE_H__

#include <glib.h>

G_BEGIN_DECLS

/**
 * gst_vulkan_builtin_instance_extensions:
 *
 * %NULL-terminated array of Vulkan instance extension names. Populated at
 * configure time from any `vulkan-builtin-instance-extensions.list` under the
 * source tree. Each file must start with `# meson-feature:` plus a Meson
 * option name; lines are merged only if that feature is allowed at configure
 * time (see `scan-vulkan-builtin-extension-lists.py`). When no file applies,
 * the array contains only %NULL.
 *
 * Used from #GstVulkanInstance default setup (after built-in surface and
 * debug extensions).
 *
 * Since: 1.30
 */
extern const gchar * const gst_vulkan_builtin_instance_extensions[];

/**
 * gst_vulkan_builtin_device_extensions:
 *
 * %NULL-terminated array of Vulkan device extension names. Populated at
 * configure time from `vulkan-builtin-device-extensions.list` files using
 * the same `# meson-feature:` convention as for instance extensions. When
 * none apply, the array contains only %NULL.
 *
 * Used from #GstVulkanDevice construction (after the built-in optional
 * extension table).
 *
 * Since: 1.30
 */
extern const gchar * const gst_vulkan_builtin_device_extensions[];

G_END_DECLS

#endif /* __GST_VK_BUILTIN_EXTENSIONS_PRIVATE_H__ */
