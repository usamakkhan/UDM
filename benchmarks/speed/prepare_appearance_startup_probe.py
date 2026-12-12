"""Create a fresh, exact-source diagnostic overlay; never edit native inputs."""
from pathlib import Path
import hashlib
import json
import sys

REPO = Path(__file__).resolve().parents[2]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def prepare(destination):
    destination = Path(destination).absolute()
    if destination.exists():
        raise RuntimeError("Use a fresh diagnostic overlay directory")
    inputs = {}
    originals = {}
    for name in ["App.cpp", "MainFeatures.hpp", "ToolbarUi.hpp"]:
        data = (REPO / "native" / name).read_bytes()
        inputs["native/" + name] = digest(data)
        originals[name] = data.decode("utf-8-sig")
    lazy_tooltips = '#include "ToolbarTooltipUi.hpp"' in originals["ToolbarUi.hpp"]
    if lazy_tooltips:
        inputs["native/ToolbarTooltipUi.hpp"] = digest((REPO / "native/ToolbarTooltipUi.hpp").read_bytes())
    replacements = []

    def change(text, old, new, owner):
        if text.count(old) != 1:
            raise RuntimeError(f"Expected one exact {owner} fragment: {old}")
        replacements.append({"owner": owner, "old": old, "new": new})
        return text.replace(old, new, 1)

    def clock(text, statement, label, owner):
        return change(text, statement, 'startupProbe::measure("' + label + '",-1,[&]{' + statement + '});', owner)

    app = originals["App.cpp"]
    for old, new in [("MainFeatures.hpp", "AppearanceProbeFeatures.hpp"), ("ToolbarUi.hpp", "AppearanceProbeToolbar.hpp")]:
        app = change(app, '#include "' + old + '"', '#include "' + new + '"', "App.cpp")
    app = change(app, "#define UDM_FINISH_POINT(stage) ((void)0)", "#define UDM_FINISH_POINT(stage) startupProbe::point(stage)", "App.cpp")
    app = change(app, "afx_msg int OnCreate(LPCREATESTRUCT c){", 'afx_msg int OnCreate(LPCREATESTRUCT c){startupProbe::Span diagnosticOnCreate("window-oncreate");', "App.cpp")
    for statement, label in [("createToolbar();", "toolbar-control-create"), ("buildTree();applyAppearance();requestToolbarCatalog(renderedAppearance);showBasket();", "oncreate-final-work")]:
        app = clock(app, statement, label, "App.cpp")
    for statement, label in [("buildTree();", "navigation-build"), ("applyAppearance();", "appearance-entry"), ("requestToolbarCatalog(renderedAppearance);", "toolbar-catalog-request"), ("showBasket();", "basket-show")]:
        # Only the final OnCreate sequence is instrumented, not command paths.
        start = app.index('startupProbe::measure("oncreate-final-work"')
        prefix, tail = app[:start], app[start:]
        end = tail.index("return 0;}")
        body, suffix = tail[:end], tail[end:]
        app = prefix + clock(body, statement, label, "App.cpp:OnCreate") + suffix

    features = originals["MainFeatures.hpp"]
    start = features.index(" void applyAppearanceSnapshot(Json p){")
    end = features.index(" void applyAppearance(){", start)
    body = features[start:end]
    stages = [
        ("applyUiLanguage(p);", "language-bind"),
        ("refreshShellLanguage();", "shell-language"),
        ('uiDark=useDarkUi(yes(p,"DarkMode"),windowsHighContrast());', "theme-choice"),
        ("themeFrame(m_hWnd);", "frame-theme"),
        ("menuTheme.apply(m_hWnd,menu.GetSafeHmenu(),uiDark,windowDpi());", "menu-theme"),
        ("applyMainFont(p);", "main-font"),
        ("rebuildToolbar();", "toolbar-rebuild"),
        ("table.SetExtendedStyle(table.GetExtendedStyle()|LVS_EX_GRIDLINES);", "table-extended-style"),
        ("table.theme(true);", "table-theme"),
        ("themeScrollbars(tree.GetSafeHwnd());", "tree-scrollbar-theme"),
        ('status.Invalidate();tree.SetBkColor(uiDark?CategoryPaneFrame::darkTree:uiBackground());tree.SetTextColor(uiDark?RGB(255,255,255):uiForeground());tree.SetItemHeight((SHORT)px(std::max(17,(int)num(p,"FontHeight",11)+5)));', "tree-colors-height"),
        ("updateTray();", "tray-register"),
        ("GetClientRect(&area);layout(area.Width(),area.Height());", "layout"),
        ("RedrawWindow(nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN|RDW_ERASE);", "redraw-request"),
        ("refreshOpenForms();", "open-forms-theme"),
        ("if(basket&&basket->GetSafeHwnd())basket->refreshTheme();", "basket-theme"),
        ("renderedAppearance=std::move(p);", "appearance-snapshot"),
    ]
    for statement, label in stages:
        body = clock(body, statement, label, "MainFeatures.hpp:applyAppearanceSnapshot")
    features = features[:start] + body + features[end:]

    toolbar = originals["ToolbarUi.hpp"]
    toolbar = change(toolbar, 'return loadBuiltInToolbarPng(appDir()/L"assets",value);', 'return startupProbe::measure("toolbar-png",value,[&]{return loadBuiltInToolbarPng(appDir()/L"assets",value);});', "ToolbarUi.hpp")
    for old, label in [("toolbarFrame(*source,0,1,w,h,state,raised)", "toolbar-frame"), ("toolbarFrame(*input,customImages?i:0,customImages?ToolbarSkinColumns:1,w,h,effect,raised)", "toolbar-frame-uncached")]:
        toolbar = change(toolbar, old, 'startupProbe::measure("' + label + '",i*3+state,[&]{return ' + old + ';})', "ToolbarUi.hpp")
    for statement, label in [
        ("loadToolbarImages();", "toolbar-image-load"),
        ("setToolbarButtons(toolbarLayout(appearancePreferences()));", "toolbar-button-install"),
        ("refreshToolbarTooltipIfCreated();" if lazy_tooltips else "themeTooltip((HWND)toolbar.SendMessage(TB_GETTOOLTIPS));", "toolbar-tooltip-theme"),
        ("while(toolbar.GetButtonCount()>0)toolbar.DeleteButton(0);", "toolbar-button-clear"),
        ('toolbar.SetMaxTextRows(str(appearancePreferences(),"ToolbarStyle","Icons and text")=="Icons only"?0:1);toolbar.SetButtonWidth(toolbarButtonWidth,toolbarButtonWidth);toolbar.SetButtonSize(CSize(toolbarButtonWidth,toolbarButtonHeight));', "toolbar-button-metrics"),
        ("toolbar.SetImageList(&normal);toolbar.SetHotImageList(&hot);toolbar.SetDisabledImageList(&disabled);", "toolbar-image-bind"),
        ('const auto style=str(prefs,"ToolbarStyle","Icons and text");toolbar.SetBitmapSize(CSize(w,h));toolbar.SetMaxTextRows(style=="Icons only"?0:1);', "toolbar-image-metrics"),
        ('toolbarButtonWidth=style=="Text only"?px(98):style=="Icons only"?w+px(18):std::max(px(55),w+px(14));toolbar.SetButtonWidth(toolbarButtonWidth,toolbarButtonWidth);', "toolbar-image-width"),
    ]:
        toolbar = clock(toolbar, statement, label, "ToolbarUi.hpp")
    # Keep the style variable in its original enclosing scope.
    toolbar = change(toolbar,
        'startupProbe::measure("toolbar-image-metrics",-1,[&]{const auto style=str(prefs,"ToolbarStyle","Icons and text");toolbar.SetBitmapSize(CSize(w,h));toolbar.SetMaxTextRows(style=="Icons only"?0:1);});',
        'const auto style=str(prefs,"ToolbarStyle","Icons and text");startupProbe::measure("toolbar-image-metrics",-1,[&]{toolbar.SetBitmapSize(CSize(w,h));toolbar.SetMaxTextRows(style=="Icons only"?0:1);});',
        "ToolbarUi.hpp")
    toolbar = change(toolbar, "auto button=toolbarDefinition(i);", 'auto button=startupProbe::measure("toolbar-button-definition",i,[&]{return toolbarDefinition(i);});', "ToolbarUi.hpp")
    toolbar = change(toolbar, "toolbar.SendMessage(TB_ADDBUTTONSW,1,(LPARAM)&button)", 'startupProbe::measure("toolbar-button-add",i,[&]{return toolbar.SendMessage(TB_ADDBUTTONSW,1,(LPARAM)&button);})', "ToolbarUi.hpp")
    toolbar = change(toolbar, "auto add=[&](CImageList& list,const Bytes& pixels){", 'auto add=[&](CImageList& list,const Bytes& pixels){startupProbe::Span diagnosticAddImage("toolbar-image-add");', "ToolbarUi.hpp")

    # Reversing every literal transformation must recover the exact input text.
    generated = {"AppearanceProbeApp.cpp": app, "AppearanceProbeFeatures.hpp": features, "AppearanceProbeToolbar.hpp": toolbar}
    reverse = {"App.cpp": app, "MainFeatures.hpp": features, "ToolbarUi.hpp": toolbar}
    for entry in reversed(replacements):
        owner = entry["owner"].split(":")[0]
        if reverse[owner].count(entry["new"]) != 1:
            raise RuntimeError("Diagnostic transformation is not uniquely reversible")
        reverse[owner] = reverse[owner].replace(entry["new"], entry["old"], 1)
    if reverse != originals:
        raise RuntimeError("Diagnostic transformations changed unapproved source text")
    for name, pin in inputs.items():
        if digest((REPO / name).read_bytes()) != pin:
            raise RuntimeError("Source changed during diagnostic preparation")
    destination.mkdir(parents=True, exist_ok=False)
    outputs = []
    for name, text in generated.items():
        data = text.encode("utf-8")
        with (destination / name).open("xb") as stream:
            stream.write(data)
        outputs.append({"name": name, "sha256": digest(data), "bytes": len(data)})
    proof = {"inputs": inputs, "outputs": outputs, "replacements": replacements, "exactlyReversible": True, "productionSourceEdited": False}
    (destination / "proof.json").write_text(json.dumps(proof, indent=2) + "\n", encoding="utf-8")
    return proof


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("Pass fresh overlay directory")
    proof = prepare(sys.argv[1])
    print(f"Prepared {len(proof['outputs'])} diagnostic overlays; {len(proof['replacements'])} exact reversible transformations")
