#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.1-or-later
# Configure-time helper: list vulkan-builtin-*-extensions.list paths under
# the tree.
import os
import sys

SKIP_DIR_NAMES = {
    '.git',
    'build',
    'builddir',
    '__pycache__',
    '.meson-private',
    'meson-private',
}


def should_skip_dir(name: str) -> bool:
    return name in SKIP_DIR_NAMES or name.startswith('.')


def main() -> None:
    if len(sys.argv) != 2:
        print('usage: scan-vulkan-builtin-extension-lists.py <source-root>',
              file=sys.stderr)
        sys.exit(1)
    root = os.path.abspath(sys.argv[1])
    inst_name = 'vulkan-builtin-instance-extensions.list'
    dev_name = 'vulkan-builtin-device-extensions.list'
    inst_paths = []
    dev_paths = []
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [d for d in dirnames if not should_skip_dir(d)]
        if inst_name in filenames:
            inst_paths.append(os.path.join(dirpath, inst_name))
        if dev_name in filenames:
            dev_paths.append(os.path.join(dirpath, dev_name))
    inst_paths.sort()
    dev_paths.sort()
    for p in inst_paths:
        print('instance:' + p)
    for p in dev_paths:
        print('device:' + p)


if __name__ == '__main__':
    main()
