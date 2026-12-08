from pathlib import Path
import html
import webbrowser


# ============================================================
# KONFIGURASI
# ============================================================

PROJECT_ROOT = Path(__file__).resolve().parent
OUTPUT_FILE = PROJECT_ROOT / "wificoin_map.html"


# ============================================================
# NODE DIAGRAM
# ============================================================

nodes = [
    {
        "title": "User klik Mulai Mesin",
        "file": "js/app.js",
        "line": 309,
        "description": "Memulai proses penggunaan coin machine",
    },

    {
        "title": "Web meminta ESP32 membuka gate",
        "file": "js/api.js",
        "line": 120,
        "description": "Mengirim request ke ESP32",
    },

    {
        "title": "ESP32 menerima request",
        "file": "ESP32/main.ino",
        "line": 450,
        "description": "Handler endpoint membuka gate",
    },

    {
        "title": "Gate Coin Machine terbuka",
        "file": None,
        "line": None,
        "description": "Hardware coin machine",
    },

    {
        "title": "ESP32 mendeteksi koin",
        "file": "ESP32/main.ino",
        "line": 520,
        "description": "Coin pulse/event diterima",
    },

    {
        "title": "Web menerima coin event",
        "file": "js/app.js",
        "line": 380,
        "description": "Memproses event koin",
    },

    {
        "title": "Timer bertambah",
        "file": "js/timer.js",
        "line": 80,
        "description": "Menambahkan waktu penggunaan",
    },
]


# ============================================================
# MEMBUAT LINK KE VS CODE
# ============================================================

def vscode_link(file, line):
    if not file or not line:
        return None

    full_path = (PROJECT_ROOT / file).resolve()

    # vscode://file/C:/project/wificoin/js/app.js:309
    return f"vscode://file/{full_path.as_posix()}:{line}:1"


# ============================================================
# MEMBUAT HTML
# ============================================================

def create_node(node):
    title = html.escape(node["title"])
    description = html.escape(node["description"])

    link = vscode_link(node["file"], node["line"])

    if link:
        file_info = f"""
        <div class="file">
            {html.escape(node["file"])}
            <br>
            <span>line {node["line"]}</span>
        </div>
        """

        return f"""
        <a class="node code-node"
           href="{link}"
           title="Open in VS Code">

            <div class="title">{title}</div>

            {file_info}

            <div class="description">
                {description}
            </div>

        </a>
        """

    return f"""
    <div class="node hardware-node">

        <div class="title">{title}</div>

        <div class="description">
            {description}
        </div>

    </div>
    """


# ============================================================
# BUAT ALUR
# ============================================================

nodes_html = []

for i, node in enumerate(nodes):

    nodes_html.append(create_node(node))

    if i < len(nodes) - 1:
        nodes_html.append("""
        <div class="arrow">↓</div>
        """)


# ============================================================
# HTML LENGKAP
# ============================================================

page = f"""
<!DOCTYPE html>

<html>

<head>

<meta charset="UTF-8">

<title>WiFiCoin System Map</title>

<style>

body {{
    margin: 0;
    padding: 40px;

    font-family:
        Arial,
        Helvetica,
        sans-serif;

    background: #111827;
    color: white;
}}

h1 {{
    text-align: center;
    margin-bottom: 40px;
}}

.flow {{
    width: 650px;
    max-width: 90%;
    margin: auto;

    display: flex;
    flex-direction: column;
    align-items: center;
}}

.node {{
    width: 500px;
    max-width: 90%;

    padding: 20px;

    box-sizing: border-box;

    border-radius: 12px;

    text-decoration: none;

    color: white;

    transition:
        transform 0.15s,
        box-shadow 0.15s;
}}

.code-node {{
    background: #1d4ed8;
    cursor: pointer;
}}

.code-node:hover {{
    transform: scale(1.03);
    box-shadow:
        0 0 20px rgba(59, 130, 246, 0.6);
}}

.hardware-node {{
    background: #b45309;
}}

.title {{
    font-size: 20px;
    font-weight: bold;

    margin-bottom: 12px;
}}

.file {{
    font-family: monospace;
    font-size: 15px;

    background: rgba(0,0,0,0.25);

    padding: 8px;

    border-radius: 6px;

    margin-bottom: 10px;
}}

.file span {{
    opacity: 0.8;
}}

.description {{
    font-size: 14px;
    opacity: 0.85;
}}

.arrow {{
    font-size: 30px;
    margin: 10px 0;
}}

</style>

</head>


<body>

<h1>WiFiCoin System Map</h1>

<div class="flow">

{"".join(nodes_html)}

</div>

</body>

</html>
"""


# ============================================================
# SIMPAN
# ============================================================

OUTPUT_FILE.write_text(
    page,
    encoding="utf-8"
)

print()
print("======================================")
print(" WiFiCoin System Map")
print("======================================")
print()
print(f"Generated:")
print(OUTPUT_FILE)
print()

webbrowser.open(OUTPUT_FILE.as_uri())