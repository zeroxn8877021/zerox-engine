# Zex Engine — A to Z badlav list
Owner: Paras Sharma (Zex Studio). Base: Godot 4.7, MIT license aur Godot credit rakha jayega.

Ho gaya:
- Engine naam: Zex Engine (version.py)
- Default branch: zex-engine
- Logo: kala gola, safed Z (icon.svg)

Aage, ek ek karke:
1. Editor UI: naya professional dark theme, naye icons, splash screen
2. Naam/credit har jagah: About, website link, export naam
3. Script: .zx naam (GDScript ke upar ZexScript layer; .gd support bhi rakhenge taaki purane projects na tootein)
4. Mobile-first editor layout, bade touch buttons
5. Touch controls nodes
6. GitHub Actions Android build (APK)

Paras ka faisla (2026-12-22): Supabase abhi nahi. Naya project format .zex hoga, nayi scripting .zx hogi.

Paras confirm (2026-12-22): splash se lekar A to Z sab Zex wala hoga, dikhne mein koi Godot reference nahi.
Note: LICENSE file aur copyright notice kanoonan rakhna padega (MIT shart), wo user ko dikhne wala branding nahi hai.

Block Scripting (Paras ka apna asset, Z Block Scripting 1.0.0, MIT):
- Engine ke andar built-in hoga, alag se install nahi
- Drag-and-drop blocks, 87 blocks, live code preview
- Blocks se .zx script banege
- Asset: https://godotengine.org/asset-library/asset/5589

Zex AI Agent + MCP bridge (2026-12-22):
- Editor plugin addons/zex_ai_agent: "Zex AI" dock panel, dark red velvet. User apni custom API key (local config mein save, hardcode nahi) aur configurable OpenAI-compatible endpoint/model se AI se chat kar sakta hai; jawab ke code block se .zx script save hoti hai. Plugin Project Settings → Plugins se enable karna padega.
- MCP bridge pehla hissa: tools/zex/zex_mcp_bridge.py, stdio JSON-RPC MCP server, sirf padhne wale tools (project info, files list, script padhna).
- Supabase login/sign-in/onboarding abhi NAHI daala gaya. Ye baad mein aayega, jab Paras bole. Abhi koi Supabase code nahi hai.
