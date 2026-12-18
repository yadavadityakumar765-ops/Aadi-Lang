"""Optional Playwright smoke test of the built WebAssembly distribution."""
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from threading import Thread
from playwright.sync_api import sync_playwright, expect
import shutil

server = ThreadingHTTPServer(("127.0.0.1", 0),
                             partial(SimpleHTTPRequestHandler, directory="playground/dist"))
Thread(target=server.serve_forever, daemon=True).start()
with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path=shutil.which('chromium'))
    page = browser.new_page()
    page.on("pageerror", lambda err: print(err))
    page.goto(f"http://127.0.0.1:{server.server_port}")
    page.get_by_text("Docs",exact=True).click()
    expect(page.locator(".prose h1")).to_have_text("Classes and dictionaries")
    page.get_by_text("Back to editor").click()
    for engine, example, answer in [('vm','parent.aadi','Sam (member) 1'),('ast','json.aadi','Ada 9'),('vm','exceptions.aadi','expected a positive integer'),('vm','student.aadi','Hello, I am Aditya'),
                                    ('ast','inheritance.aadi','Milo says woof'),
                                    ('vm','dictionary.aadi','[Ada, Jo] 12 2'),('vm','fibonacci.aadi','55'),('ast','factorial.aadi','720')]:
        page.get_by_label("Engine").select_option(engine)
        page.get_by_label("Example").select_option(example)
        page.get_by_text("▶ Run").click()
        expect(page.locator("pre")).to_have_text(answer)
    for tab, text in [('Tokens','fact'),('Bytecode','CALL'),('AST','block')]:
        page.get_by_text(tab,exact=True).click()
        expect(page.locator("article").last).to_contain_text(text)
    browser.close()
server.shutdown()
print("Browser passed")
