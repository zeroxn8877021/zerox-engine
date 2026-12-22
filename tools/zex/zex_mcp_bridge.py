#!/usr/bin/env python3
"""Zex MCP Bridge — Paras Sharma, Zex Studio.

Chhota MCP (Model Context Protocol) server, stdio par JSON-RPC 2.0.
Bahar ke AI tools ko Zex project ki jaankari deta hai:
project file padhna, files list karna, script padhna.

Ye pehla hissa hai — sirf padhne wale tools hain, kuch badalta nahi.

Chalana:
    python3 tools/zex/zex_mcp_bridge.py [--project /path/to/project]

Project path na do to ZEX_PROJECT_PATH env, warna current folder.
"""

import argparse
import json
import os
import sys
from pathlib import Path

SERVER_NAME = "zex-mcp-bridge"
SERVER_VERSION = "0.1.0"
PROTOCOL_VERSION = "2024-11-05"

MAX_LIST_FILES = 200
MAX_READ_BYTES = 200_000
SKIP_DIRS = {".git", ".zex", "__pycache__", "node_modules"}
READABLE_SUFFIXES = {".zx", ".gd", ".txt", ".md", ".cfg", ".json", ".zex"}
SECRET_HINTS = ("api_key", "apikey", "token", "secret", "password")

PROJECT_ROOT = Path.cwd()


def project_file(root):
    """project.zex pehle, warna purani project file."""
    for name in ("project.zex", "project.godot"):
        candidate = root / name
        if candidate.is_file():
            return candidate
    return None


def safe_path(root, relative):
    """Project ke bahar ka path rokta hai."""
    target = (root / relative).resolve()
    if target != root.resolve() and root.resolve() not in target.parents:
        raise ValueError("Path project ke bahar hai: %s" % relative)
    return target


def tool_project_info(args):
    root = Path(args.get("project_path") or PROJECT_ROOT).expanduser().resolve()
    path = project_file(root)
    if path is None:
        return "Project file nahi mili (project.zex / project file) is folder mein: %s" % root
    lines = ["Project folder: %s" % root, "Project file: %s" % path.name, ""]
    for raw in path.read_text(encoding="utf-8", errors="replace").splitlines():
        lowered = raw.lower()
        if any(hint in lowered for hint in SECRET_HINTS):
            continue  # key/secret wali line kabhi bahar nahi bhejni
        lines.append(raw)
    return "\n".join(lines)


def tool_list_files(args):
    root = Path(args.get("project_path") or PROJECT_ROOT).expanduser().resolve()
    start = safe_path(root, args.get("directory") or ".")
    if not start.is_dir():
        return "Folder nahi mila: %s" % args.get("directory", ".")
    suffix = (args.get("extension") or "").lower()
    found = []
    for dirpath, dirnames, filenames in os.walk(start):
        dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
        for name in sorted(filenames):
            if suffix and not name.lower().endswith(suffix):
                continue
            found.append(str((Path(dirpath) / name).relative_to(root)))
            if len(found) >= MAX_LIST_FILES:
                found.append("... (list %d files par roki gayi)" % MAX_LIST_FILES)
                return "\n".join(found)
    return "\n".join(found) if found else "(koi file nahi mili)"


def tool_read_script(args):
    root = Path(args.get("project_path") or PROJECT_ROOT).expanduser().resolve()
    relative = args.get("path") or ""
    if not relative:
        return "path dena padega, jaise: scripts/player.zx"
    target = safe_path(root, relative)
    if target.suffix.lower() not in READABLE_SUFFIXES:
        return "Ye file type padhna allowed nahi hai: %s" % target.suffix
    if not target.is_file():
        return "File nahi mili: %s" % relative
    data = target.read_bytes()[:MAX_READ_BYTES]
    return data.decode("utf-8", errors="replace")


TOOLS = [
    {
        "name": "zex_project_info",
        "description": "Zex project ki jaankari: project.zex (ya purani project file) padh kar deta hai. Secret/key wali lines hata di jaati hain.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_path": {"type": "string", "description": "Project folder ka path (optional)"}
            },
        },
        "handler": tool_project_info,
    },
    {
        "name": "zex_list_files",
        "description": "Zex project ki files list karta hai, chaaho to ek folder ya ek extension (.zx) tak seemit karke.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_path": {"type": "string", "description": "Project folder ka path (optional)"},
                "directory": {"type": "string", "description": "Project ke andar ka folder, jaise scripts (optional)"},
                "extension": {"type": "string", "description": "Sirf is extension ki files, jaise .zx (optional)"},
            },
        },
        "handler": tool_list_files,
    },
    {
        "name": "zex_read_script",
        "description": "Project ke andar ki script/text file padh kar deta hai, jaise scripts/player.zx. Project ke bahar ka path allowed nahi.",
        "inputSchema": {
            "type": "object",
            "properties": {
                "project_path": {"type": "string", "description": "Project folder ka path (optional)"},
                "path": {"type": "string", "description": "Project ke relative file path, jaise scripts/player.zx"},
            },
            "required": ["path"],
        },
        "handler": tool_read_script,
    },
]


def public_tools():
    return [
        {"name": t["name"], "description": t["description"], "inputSchema": t["inputSchema"]}
        for t in TOOLS
    ]


def handle(request):
    method = request.get("method", "")
    request_id = request.get("id")
    params = request.get("params") or {}

    if method.startswith("notifications/"):
        return None
    if method == "initialize":
        result = {
            "protocolVersion": PROTOCOL_VERSION,
            "capabilities": {"tools": {}},
            "serverInfo": {"name": SERVER_NAME, "version": SERVER_VERSION},
        }
    elif method == "ping":
        result = {}
    elif method == "tools/list":
        result = {"tools": public_tools()}
    elif method == "tools/call":
        name = params.get("name", "")
        arguments = params.get("arguments") or {}
        tool = next((t for t in TOOLS if t["name"] == name), None)
        if tool is None:
            return error_response(request_id, -32602, "Aisa tool nahi hai: %s" % name)
        try:
            text = tool["handler"](arguments)
            result = {"content": [{"type": "text", "text": text}], "isError": False}
        except Exception as exc:  # tool error MCP style mein, server band nahi hota
            result = {"content": [{"type": "text", "text": "Error: %s" % exc}], "isError": True}
    else:
        return error_response(request_id, -32601, "Method nahi mila: %s" % method)

    return {"jsonrpc": "2.0", "id": request_id, "result": result}


def error_response(request_id, code, message):
    return {"jsonrpc": "2.0", "id": request_id, "error": {"code": code, "message": message}}


def main():
    global PROJECT_ROOT
    parser = argparse.ArgumentParser(description="Zex MCP Bridge (Paras Sharma, Zex Studio)")
    parser.add_argument("--project", default=os.environ.get("ZEX_PROJECT_PATH", "."),
                        help="Zex project folder ka path")
    args = parser.parse_args()
    PROJECT_ROOT = Path(args.project).expanduser().resolve()

    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            request = json.loads(line)
        except json.JSONDecodeError:
            print(json.dumps(error_response(None, -32700, "JSON samajh nahi aaya")), flush=True)
            continue
        response = handle(request)
        if response is not None:
            print(json.dumps(response), flush=True)


if __name__ == "__main__":
    main()
