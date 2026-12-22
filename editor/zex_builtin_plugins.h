/**************************************************************************/
/*  zex_builtin_plugins.h                                                 */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#pragma once

#include "core/variant/variant.h"

// Zex Engine built-in editor plugins (Z Block Scripting, Zex AI Agent,
// Zex Touch Controls).
//
// The plugin sources live in the engine repo under addons/, but a project
// only sees plugins inside its own res://addons/ folder, and the editor APK
// does not ship the repo's addons/ folder as loose files it could copy from.
// So the sources are embedded in the editor binary (see
// zex_builtin_plugins.cpp, generated from addons/) and written into a
// project when the project is created, or the first time an older project
// is opened. The caller then enables them through the normal
// "editor_plugins/enabled" project setting, so they behave exactly like
// regular addons afterwards (including being disable-able by the user).
//
// Existing files are never overwritten, so user edits to an installed
// plugin survive. r_enabled_plugin_paths receives the
// "res://addons/<name>/plugin.cfg" path of every plugin that is fully
// present after the install attempt. Returns true only if every built-in
// plugin is fully present.
bool zex_install_builtin_plugins(const String &p_project_path, PackedStringArray &r_enabled_plugin_paths);

// Project setting marking that the built-in plugins were already installed
// into a project once. After that the editor never reinstalls or
// re-enables them on its own, so disabling/removing them sticks.
static constexpr const char *ZEX_BUILTIN_PLUGINS_INSTALLED_SETTING = "zex/builtin_plugins_installed";
