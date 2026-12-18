"""Exercise every lesson using the real WebAssembly worker."""
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from threading import Thread
from playwright.sync_api import sync_playwright, expect
import shutil

solutions = [
    ('Hello!', 'Hello, Aadi!'),
    ('width + height', 'width * height'),
    ('return n;', 'if(n<0){return -n;}return n;'),
    ('n--;', 'total += n; n--;'),
    ('items[0]', 'items[len(items)-1]'),
    ('return 0;', 'if(has(scores,name)){return scores[name];}return 0;'),
    ('return this.value;', 'this.value++; return this.value;'),
    ('extends Animal {', 'extends Animal {fn sound()->string{return "meow";}'),
]
server = ThreadingHTTPServer(("127.0.0.1",0),
    partial(SimpleHTTPRequestHandler,directory="playground/dist"))
Thread(target=server.serve_forever,daemon=True).start()
with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path=shutil.which('chromium'))
    page = browser.new_page(viewport={"width":390,"height":850})
    page.goto(f'http://127.0.0.1:{server.server_port}/')
    page.get_by_text("Learn",exact=True).click()
    for i,(old,new) in enumerate(solutions):
        expect(page.locator('#number')).to_have_text(f'Lesson {i+1}')
        editor=page.locator('#editor')
        page.locator('#check').click()
        expect(page.locator('#output')).to_contain_text("Received:")
        editor.fill(editor.input_value().replace(old,new))
        page.locator('#check').click()
        expect(page.locator('#score')).to_have_text(f"{i+1} / 8 complete")
        if i!=7:
            page.locator('#next').click()
    expect(page.locator('#output')).to_contain_text("Course complete!")
    assert page.evaluate("document.documentElement.scrollWidth<=innerWidth")
    browser.close()
server.shutdown()
print("All 8 lesson checks passed")
