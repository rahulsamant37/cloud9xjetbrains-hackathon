"""Run from repository root. Optional second argument is a private rounds.tsv."""

from pathlib import Path
from playwright.sync_api import sync_playwright
import os
import sys

with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path=os.getenv("CHROME_PATH") or None)
    page = browser.new_page(viewport={"width": 1440, "height": 960}, offline=True)
    errors = []
    page.on("pageerror", lambda e: errors.append(str(e)))
    page.set_default_timeout(4000)
    page.goto(
        Path(sys.argv[1] if len(sys.argv) > 1 else "index.html").resolve().as_uri()
    )

    def click(label):
        page.get_by_role("button", name=label, exact=True).click()

    def has(part):
        assert part in page.locator("body").inner_text(), part

    has("14 / 23 · 61%")
    has("3 / 21 · 14%")
    click("Plants")
    click("Evidence")
    if len(sys.argv) > 2:
        page.get_by_label("Load local round log").set_input_files(sys.argv[2])
        page.get_by_text("VOD queue · local only").wait_for()
        click("Unload")
    click("Close")
    click("Playoff")
    has("2 / 3 · 67%")
    click("Swiss")
    click("Origins")
    click("A Lobby, 9")
    has("4 / 9 · 44%")
    click("C Lobby, 23")
    click("Add to prep")
    click("Prep sheet (1)")
    page.locator("textarea").fill("Hold. <rotate> & regroup")
    page.reload()
    click("Prep sheet (1)")
    assert page.locator("textarea").input_value() == "Hold. <rotate> & regroup"
    with page.expect_download() as dl:
        click("Export notes")
    assert "Hold. <rotate> & regroup" in dl.value.path().read_text()
    click("Utility")
    click("Defense")
    page.get_by_label("Round phase").select_option("0")
    page.get_by_text("Razorvine", exact=True).first.click()
    has("19")
    click("Playoff")
    has("0 / 12")
    click("Operator")
    has("5 / 7 · 71%")
    click("Kills")
    click("Evidence")
    click("Close")
    page.get_by_label("Team").select_option("opp")
    click("Attack")
    click("How it works")
    click("Close")
    click("Utility")
    n = page.evaluate("""() => {
      let n=0;
      for(const [i,q] of D.signals.entries()){
       home=q.home;attack=q.attack;phase=q.phase;agent=q.agent;picked=i;
       for (const z of q.spots) for(hold of [false,true])for(layer of [0,1]){
        zone=z.z;render();n++;
        if(zone!==z.z||picked!==i||/NaN|undefined|Infinity/.test(document.querySelector('#app').innerText))throw Error('bad view '+i);
       }
      }return n;
    }""")
    for w in [360, 390, 768, 1024, 1280, 1440]:
        page.set_viewport_size({"width": w, "height": 850})
        for tab in ["Utility", "Operator", "Prep sheet (1)"]:
            click(tab)
            assert page.evaluate("document.documentElement.scrollWidth<=innerWidth"), (
                tab,
                w,
            )
    assert not errors, errors
    print(n, "utility views and six screen widths passed offline")
    browser.close()
