"""Exercise the published pages below a project subpath, without game files.

The small DOM fixture checks startup/rendering contracts, not visual layout or a
full browser. Real browser interaction and layout checks remain separate.
"""
from collections import Counter
import hashlib
from html.parser import HTMLParser
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
from urllib.parse import parse_qs, unquote, urljoin, urlsplit

ROOT = Path(__file__).resolve().parents[1]
ROUTES = {"": "home", "progress/": "progress", "progress/matches/": "matches",
          "progress/history/": "history", "progress/scope/": "scope", "progress/contributors/": "contributors",
          "how/": "how", "standards/": "standards", "research/": "research", "join/": "join"}


class Page(HTMLParser):
    def __init__(self, text):
        super().__init__(convert_charrefs=True)
        self.nodes, self.ids, self.urls, self.scripts = [], [], [], {}
        self.html = {}
        self.current_script = None
        self.stack = []
        self.feed(text)

    def handle_starttag(self, tag, attributes):
        attrs = dict(attributes)
        node = {"tag": tag, "attrs": attrs, "text": ""}
        self.nodes.append(node)
        if tag not in {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "param", "source", "track", "wbr"}:
            self.stack.append(node)
        if tag == "html":
            self.html = attrs
        if "id" in attrs:
            self.ids.append(attrs["id"])
        for attr in ("href", "src"):
            if attrs.get(attr):
                self.urls.append((tag, attr, attrs[attr]))
        if tag == "script" and attrs.get("id"):
            self.current_script = attrs["id"]
            self.scripts[self.current_script] = ""

    def handle_endtag(self, tag):
        for index in range(len(self.stack) - 1, -1, -1):
            if self.stack[index]["tag"] == tag:
                del self.stack[index:]
                break
        if tag == "script":
            self.current_script = None

    def handle_data(self, data):
        for node in self.stack:
            node["text"] += data
        if self.current_script:
            self.scripts[self.current_script] += data


# Null IDs really return null: a page-global handler for an absent widget fails
# here just as in a browser. This deliberately does not manufacture missing IDs.
DOM_RUNNER = r'''
const fs = require("node:fs");
const vm = require("node:vm");
const input = JSON.parse(fs.readFileSync(0, "utf8"));
const failures = [], requests = [];
process.on("unhandledRejection", error => failures.push(String(error.stack || error)));
class Node {
  constructor(tag="div", attrs={}) {
    this.tagName=tag.toUpperCase(); this.attrs={...attrs}; this.children=[];
    this.dataset={}; this.style={}; this.value=attrs.value || ""; this.clientWidth=640;
    this.textContent=""; this.innerHTML=""; this.parentElement=null;
    this.className=attrs.class || "";
    for(const [key,value] of Object.entries(attrs)) if(key.startsWith("data-"))
      this.dataset[key.slice(5).replace(/-([a-z])/g,(_,c)=>c.toUpperCase())]=value;
    const names=new Set(this.className.split(/\s+/).filter(Boolean));
    this.classList={add:(...values)=>values.forEach(v=>names.add(v)), remove:(...values)=>values.forEach(v=>names.delete(v)),
      contains:value=>names.has(value), toggle:(value,on)=>{const yes=on ?? !names.has(value); yes?names.add(value):names.delete(value); return yes;}};
  }
  append(...nodes){ this.children.push(...nodes); for(const node of nodes) if(node && typeof node==="object") node.parentElement=this; }
  appendChild(node){this.append(node); return node;}
  replaceChildren(...nodes){this.children=[]; this.append(...nodes); if(this.tagName==="SELECT"&&nodes[0]) this.value=nodes[0].value;}
  setAttribute(key,value){this.attrs[key]=String(value);}
  getAttribute(key){return this.attrs[key] ?? null;}
  addEventListener(name, fn){this["on"+name]=fn;} focus(){} select(){} scrollIntoView(){}
  querySelectorAll(){return [];}
  querySelector(){return null;}
  closest(){return new Node("details");}
}
const nodes=input.nodes.map(node=>{const result=new Node(node.tag,node.attrs);result.textContent=node.text;return result;});
const ids=new Map(nodes.filter(node=>node.attrs.id).map(node=>[node.attrs.id,node]));
for(const [id,text] of Object.entries(input.scripts)) if(ids.has(id)) ids.get(id).textContent=text;
const html=nodes.find(node=>node.tagName==="HTML");
const matches=(node, selector)=>{
  if(selector.includes(" ") || selector.includes(":")) return false;
  if(selector.startsWith(".")) return node.className.split(/\s+/).includes(selector.slice(1));
  const attr=selector.match(/^\[([^=\]]+)(?:=["']?([^"'\]]+)["']?)?\]$/);
  if(attr) return attr[1] in node.attrs && (attr[2]===undefined || node.attrs[attr[1]]===attr[2]);
  return node.tagName.toLowerCase()===selector;
};
const document={documentElement:html, body:nodes.find(node=>node.tagName==="BODY"), baseURI:input.url,
  getElementById:id=>ids.get(id)||null, createElement:tag=>new Node(tag), createElementNS:(_,tag)=>new Node(tag),
  createTextNode:text=>{const node=new Node("#text");node.textContent=text;return node;},
  querySelectorAll:selector=>nodes.filter(node=>matches(node,selector)),
  querySelector:selector=>nodes.find(node=>matches(node,selector))||null, addEventListener(){}};
const context={document, console, Intl, URL, URLSearchParams, AbortController, Date, Set, Map, Option:function(text,value){const n=new Node("option");n.textContent=text;n.value=value;return n;},
  navigator:{}, location:new URL(input.url), setTimeout, clearTimeout,
  requestAnimationFrame:callback=>setTimeout(callback,0), cancelAnimationFrame:clearTimeout,
  fetch:async raw=>{const url=new URL(String(raw),input.url);requests.push(url.href);
    const file=url.pathname.split("/").pop();
    const valid=url.pathname===input.prefix+file && ["progress.json","dashboard.json"].includes(file);
    if(!valid) throw new Error("Incorrect public data URL: "+url.href);
    if(input.failFetch) return {ok:false,status:503,json:async()=>{throw new Error("Unavailable");}};
    return {ok:true,status:200,json:async()=>input.data[file]};}};
context.window=context; context.addEventListener=()=>{};
vm.createContext(context);
try{vm.runInContext(input.code,context,{filename:"app.js",timeout:3000});}catch(error){failures.push(String(error.stack||error));}
setTimeout(()=>{
  if(input.mapAction==="empty") {
    const target=ids.get("scope-target");
    target.value=input.empty; target.onchange();
  } else if(input.mapAction) ids.get("map-"+input.mapAction).onclick();
  if(input.filter) {
    const family=ids.get("unit-family"), search=ids.get("unit-search");
    family.value=input.filter; family.onchange();
    search.value=input.query; search.oninput();
  }
  const visible={};for(const [id,node] of ids) visible[id]={text:node.textContent,children:node.children.length};
  process.stdout.write(JSON.stringify({failures,requests,visible,state:html.dataset}));
},25);
'''


class SiteTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        spec = importlib.util.spec_from_file_location("site_builder_under_test", ROOT / "Tools/build_site.py")
        cls.builder = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(cls.builder)
        cls.rendered = cls.builder.render_pages(ROOT)
        cls.pages = {path: Page(text) for path, text in cls.rendered.items()}

    def test_ten_real_pages_have_unique_ids_and_correct_base(self):
        expected = {f"site/{route}index.html" for route in ROUTES}
        self.assertEqual(expected, set(self.rendered))
        for route, key in ROUTES.items():
            page = self.pages[f"site/{route}index.html"]
            with self.subTest(route=route):
                self.assertEqual(key, page.html["data-page"])
                self.assertEqual("../" * route.count("/") if route else "./", page.html["data-root"])
                self.assertEqual([], [value for value, count in Counter(page.ids).items() if count > 1])
                self.assertIn("main", page.ids)
                self.assertEqual(1, sum(node["tag"] == "h1" for node in page.nodes))

    def test_internal_links_assets_and_fragments_resolve_below_subpath(self):
        self.assertFalse([path for path in self.rendered if not (ROOT / path).is_file()], "Run the builder before validating published destinations")
        for prefix in ("/", "/Duel-Links-Decomp/"):
            for path, page in self.pages.items():
                route = path.removeprefix("site/").removesuffix("index.html")
                current = f"https://example.test{prefix}{route}"
                for tag, attr, value in page.urls:
                    target = urlsplit(urljoin(current, value))
                    if target.scheme in {"mailto", "tel", "data"} or target.netloc != "example.test":
                        continue
                    with self.subTest(prefix=prefix, page=path, url=value):
                        self.assertTrue(target.path.startswith(prefix), "Link escaped the GitHub repository subpath")
                        relative = unquote(target.path[len(prefix):])
                        local = ROOT / "site" / relative
                        if target.path.endswith("/"):
                            relative += "index.html"
                            local /= "index.html"
                        self.assertTrue(local.is_file(), f"Missing destination: {local}")
                        if target.fragment and relative.endswith(".html"):
                            destination = self.pages.get("site/" + relative) or Page(local.read_text(encoding="utf-8"))
                            self.assertIn(unquote(target.fragment), destination.ids, "Broken fragment destination")

    def test_page_widgets_and_accessible_references_are_complete(self):
        groups = {
            "progress/matches/": {"unit-search", "unit-family", "platform-panel", "platform-title", "platform-status", "unit-list", "target-list", "steam-tab", "cn-tab"},
            "progress/history/": {"trend-bytes-chart", "trend-functions-chart", "daily-model-chart", "trend-note", "history-table"},
            "progress/scope/": {"scope-target", "scope-map", "scope-map-note", "scope-table"},
            "progress/contributors/": {"contributor-list", "model-list", "attribution-note"},
            "standards/": {"standards-title", *(f"q{i}" for i in range(1, 15))},
            "how/": {"method-detail", "method-copy", "method-command"},
            "research/": {"binding-count", "contract-count", "export-count"},
            "join/": {"agent-prompt-text", "copy-agent-prompt", "copy-status"},
        }
        for route, required in groups.items():
            self.assertTrue(required <= set(self.pages[f"site/{route}index.html"].ids), f"Incomplete {route} widget: {required}")
        for path, page in self.pages.items():
            for node in page.nodes:
                for attribute in ("for", "aria-labelledby", "aria-describedby", "aria-controls"):
                    for referenced in (node["attrs"].get(attribute) or "").split():
                        with self.subTest(page=path, attribute=attribute, reference=referenced):
                            self.assertIn(referenced, page.ids)

    def test_home_separates_acceptance_dates_from_the_latest_rebuild(self):
        page = self.pages["site/index.html"]
        report = json.loads(page.scripts["initial-dashboard"])
        dates = [n["text"] for n in page.nodes if n["tag"] == "time"]
        self.assertEqual(report["integration"]["completed_at"][:10], dates[0])
        accepted = [u["first_accepted_date"] or "Unknown" for u in report["units"] if u["status"] == "integrated"]
        self.assertEqual(sorted(accepted, reverse=True)[:5], dates[1:])
        for name in ("relic.svg", "millennium-puzzle.png"):
            asset = next(value for _, _, value in page.urls if name in value)
            self.assertEqual([self.builder.asset_hash(ROOT / "site" / name)], parse_qs(urlsplit(asset).query)["v"])

    def test_styles_and_runtime_use_current_content_hashes(self):
        for path, page in self.pages.items():
            for name in ("style.css", "app.js"):
                links = [value for _, _, value in page.urls if urlsplit(value).path.endswith("/" + name)]
                with self.subTest(page=path, asset=name):
                    self.assertEqual(1, len(links))
                    expected = hashlib.sha256((ROOT / "site" / name).read_bytes()).hexdigest()[:12]
                    self.assertEqual([expected], parse_qs(urlsplit(links[0]).query).get("v"))

    def test_embedded_evidence_is_exact_public_data_not_fallback_counts(self):
        for path, page in self.pages.items():
            for element, filename in (("initial-progress", "progress.json"), ("initial-dashboard", "dashboard.json")):
                with self.subTest(page=path, evidence=element):
                    self.assertIn(element, page.scripts)
                    expected = json.loads((ROOT / "site" / filename).read_text(encoding="utf-8"))
                    self.assertEqual(expected, json.loads(page.scripts[element]))

    def test_page_and_runtime_text_have_no_double_encoded_symbols(self):
        sources = {**self.rendered, "site/app.js": (ROOT / "site/app.js").read_text(encoding="utf-8")}
        for path, source in sources.items():
            with self.subTest(path=path):
                for damaged in ("\u00c2\u00b7", "\u00e2\u0153\u201c", "\u00e2\u2020", "\ufffd"):
                    self.assertNotIn(damaged, source, "UTF-8 text was decoded and encoded again incorrectly")

    def test_each_match_has_one_proof_and_credits_count_the_same_work(self):
        page = self.pages["site/progress/matches/index.html"]
        units = json.loads(page.scripts["initial-progress"])["units"]
        expected = [unit for unit in units if unit["target"] == "steam-27397970"]
        proofs = [node["text"] for node in page.nodes if node["attrs"].get("class") == "unit"]
        self.assertEqual(len(expected), len(proofs))
        self.assertEqual(len(expected), len({unit["original_rva"].lower() for unit in expected}))
        for unit in expected:
            self.assertEqual(1, sum(unit["name"] in proof and unit["body_sha256"] in proof
                                    and self.builder.MATCH_FAMILIES[unit["boundary"]] in proof
                                    and "Inspect proof" in proof for proof in proofs))

        board = self.pages["site/progress/contributors/index.html"]
        data = json.loads(board.scripts["initial-dashboard"])
        visible = " ".join(node["text"] for node in board.nodes if node["tag"] == "main")
        for group in ("contributors", "models"):
            self.assertEqual(len(units), sum(row["units"] for row in data[group]))
            self.assertEqual(sum(unit["body_bytes"] for unit in units),
                             sum(row["body_bytes"] for row in data[group]))
            for row in data[group]:
                self.assertIn(row["label"], visible)

    def test_progress_uses_only_current_full_dll_inventory(self):
        page = self.rendered["site/progress/index.html"]
        data = json.loads((ROOT / "site/progress.json").read_bytes())
        for html in self.rendered.values():
            self.assertNotIn("26718015", html)
            self.assertNotIn("steam-current", html)
            self.assertNotIn("steam-previous", html)
        self.assertEqual({"steam-27397970"}, {u["target"] for u in data["units"]})
        for key in ("steam-27397970",):
            inv = json.loads((ROOT / "site" / (key + "-inventory.json")).read_bytes())
            units = [u for u in data["units"] if u["target"] == key and u["status"] == "matched"]
            for field, done in (("functions", len(units)), ("body_bytes", sum(u["body_bytes"] for u in units))):
                self.assertIn(f'<progress max="{inv[field]}" value="{done}"', page)
                self.assertIn(f'{inv[field]-done:,} remaining', page)
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory)
            shutil.copytree(ROOT / "site", path / "site")
            inv["target_sha256"] = "0"*64
            (path / "site/steam-27397970-inventory.json").write_text(json.dumps(inv))
            with self.assertRaisesRegex(ValueError, "inventory"):
                self.builder.render_pages(path)

    def test_generated_pages_are_current_and_deterministic(self):
        self.assertEqual(self.rendered, self.builder.render_pages(ROOT))
        self.builder.build(ROOT, check=True)
        for path, text in self.rendered.items():
            self.assertEqual(text, (ROOT / path).read_text(encoding="utf-8"))
        actual = {path.relative_to(ROOT).as_posix() for path in (ROOT / "site").rglob("*.html")
                  if "templates" not in path.relative_to(ROOT / "site").parts}
        self.assertEqual(set(self.rendered), actual, "An obsolete generated HTML page is still publishable")

    def test_stale_html_and_asset_changes_require_regeneration(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            shutil.copytree(ROOT / "site", root / "site")
            self.builder.build(root)
            (root / "site/progress/history/index.html").write_text("obsolete page", encoding="utf-8")
            with self.assertRaises(ValueError):
                self.builder.build(root, check=True)
            self.builder.build(root)
            original = (root / "site/progress/matches/index.html").read_text(encoding="utf-8")
            with (root / "site/style.css").open("a", encoding="utf-8") as output:
                output.write("\n/* changed asset must invalidate every page */\n")
            with self.assertRaises(ValueError):
                self.builder.build(root, check=True)
            self.builder.build(root)
            self.assertNotEqual(original, (root / "site/progress/matches/index.html").read_text(encoding="utf-8"))
            self.builder.build(root, check=True)

    @unittest.skipUnless(shutil.which("node"), "Node is required for the runtime contract checks")
    def test_filtered_ledger_counts_only_visible_bytes(self):
        page = self.pages["site/progress/matches/index.html"]
        code = (ROOT / "site/app.js").read_text(encoding="utf-8")
        units = json.loads(page.scripts["initial-progress"])["units"]
        for family, label in self.builder.MATCH_FAMILIES.items():
            self.assertIn(f'<option value="{family}">', self.rendered["site/progress/matches/index.html"])
            for query in (label.upper(), "not-a-match"):
                request = dict(nodes=page.nodes, scripts=page.scripts, code=code, data={},
                               url="https://example.test/progress/matches/", prefix="/",
                               filter=family, query=query, failFetch=True)
                result = subprocess.run(["node", "-e", DOM_RUNNER], input=json.dumps(request), text=True,
                                        capture_output=True, timeout=10, encoding="utf-8", check=True)
                outcome = json.loads(result.stdout)
                self.assertEqual([], outcome["failures"])
                shown = [u for u in units if u["boundary"] == family and query == label.upper()]
                self.assertEqual(f'{len(shown):,} of {len(units):,} functions · '
                                 f'{sum(u["body_bytes"] for u in shown):,} of '
                                 f'{sum(u["body_bytes"] for u in units):,} bytes',
                                 outcome["visible"]["platform-status"]["text"])

    @unittest.skipUnless(shutil.which("node"), "Node is required for the runtime contract checks")
    def test_map_selects_largest_then_wraps_and_handles_empty_build(self):
        page = self.pages["site/progress/scope/index.html"]
        code = (ROOT / "site/app.js").read_text(encoding="utf-8")
        dashboard = json.loads(page.scripts["initial-dashboard"])
        measured = sorted(dashboard["size_map"], key=lambda u: (-u["body_bytes"], u["id"]))
        empty = next(t["id"] for t in dashboard["targets"] if not t["enrolled_units"])
        for action, expected in (("", measured[0]), ("prev", measured[-1]), ("next", measured[1]), ("empty", None)):
            request = dict(nodes=page.nodes, scripts=page.scripts, code=code, data={},
                           url="https://example.test/progress/scope/", prefix="/",
                           mapAction=action, empty=empty, failFetch=True)
            result = subprocess.run(["node", "-e", DOM_RUNNER], input=json.dumps(request), text=True,
                                    capture_output=True, timeout=10, encoding="utf-8", check=True)
            outcome = json.loads(result.stdout)
            self.assertEqual([], outcome["failures"])
            values = outcome["visible"]
            self.assertEqual(format(len(measured) if expected else 0, ","), values["map-count"]["text"])
            self.assertEqual(format(sum(u["body_bytes"] for u in measured) if expected else 0, ","),
                             values["map-bytes"]["text"])
            if expected:
                self.assertEqual(expected["name"], values["map-name"]["text"])
                self.assertEqual(f'{expected["body_bytes"]:,} bytes', values["map-size"]["text"])
                self.assertEqual(1, values["map-source"]["children"])

    def test_inconsistent_counts_and_invented_engine_percentage_cannot_render(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            shutil.copytree(ROOT / "site", root / "site")
            path = root / "site/progress.json"
            original = json.loads(path.read_text(encoding="utf-8"))
            changed = json.loads(json.dumps(original))
            changed["summary"]["verified_functions"] += 1
            path.write_text(json.dumps(changed), encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "disagree"):
                self.builder.render_pages(root)
            original["summary"]["completion_percent"] = 100
            path.write_text(json.dumps(original), encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "Whole-engine"):
                self.builder.render_pages(root)

    @unittest.skipUnless(shutil.which("node"), "Node is required for the runtime contract checks")
    def test_each_page_initializes_with_real_data_and_explicit_network_failure(self):
        code = (ROOT / "site/app.js").read_text(encoding="utf-8")
        data = {name: json.loads((ROOT / "site" / name).read_text(encoding="utf-8")) for name in ("progress.json", "dashboard.json")}
        for route in ROUTES:
            page = self.pages[f"site/{route}index.html"]
            for failed in (False, True):
                with self.subTest(route=route, unavailable=failed):
                    request = {"nodes": page.nodes, "scripts": page.scripts, "code": code, "data": data,
                               "url": f"https://example.test/Duel-Links-Decomp/{route}", "prefix": "/Duel-Links-Decomp/", "failFetch": failed}
                    result = subprocess.run(["node", "-e", DOM_RUNNER], input=json.dumps(request), text=True,
                                            capture_output=True, timeout=10, encoding="utf-8")
                    self.assertEqual(0, result.returncode, result.stderr)
                    outcome = json.loads(result.stdout)
                    self.assertEqual([], outcome["failures"])
                    self.assertTrue(outcome["requests"], "Runtime never requested current public evidence")
                    self.assertEqual("snapshot" if failed else "ready", outcome["state"].get("progress"))
                    if any(identity in page.ids for identity in ("enrolled-bytes", "trend-bytes-chart", "scope-map", "contributor-list", "roadmap")):
                        self.assertEqual("snapshot" if failed else "ready", outcome["state"].get("dashboard"))
                    for identity, value in (("function-count", data["progress.json"]["summary"]["verified_functions"]),
                                            ("byte-count", data["progress.json"]["summary"]["matched_body_bytes"]),
                                            ("enrolled-bytes", data["dashboard.json"]["scope"]["enrolled_body_bytes"])):
                        if identity in outcome["visible"]:
                            self.assertEqual(f"{value:,}", outcome["visible"][identity]["text"])
                    for identity in ("load-status", "dashboard-status", "updated-at"):
                        if identity in outcome["visible"]:
                            text = outcome["visible"][identity]["text"].lower()
                            self.assertNotIn("loading", text)


if __name__ == "__main__":
    unittest.main()
