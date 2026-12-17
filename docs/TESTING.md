# Testing Aadi

CTest launches tests/test.py with the built executable. Each success case compares independent expected output against the AST, VM levels and serialized execution. Negative cases require exit code 1 and an Aadi diagnostic. Run python3 tests/browser.py after building playground/dist with Playwright and Chromium installed.
