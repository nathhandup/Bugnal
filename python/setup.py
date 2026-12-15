import os
import sys
from pathlib import Path

    
# .parents[0] = utils/
# .parents[1] = python/
# .parents[2] = music-journal/

def loadPaths():
    loader_dir = (Path(__file__).resolve().parents[0] / "utils").resolve()
    if str(loader_dir) not in sys.path:
        sys.path.insert(0, str(loader_dir))
    
    pyd_dir = (Path(__file__).resolve().parents[1] / "build").resolve()
    if str(pyd_dir) not in sys.path:
        sys.path.insert(0, str(pyd_dir))

    ui_dir = (Path(__file__).resolve().parents[0] / "UI").resolve()
    if str(ui_dir) not in sys.path:
       sys.path.insert(0, str(ui_dir))

    file_path = (Path(__file__).resolve().parents[1]).resolve()
    if str(file_path) not in sys.path:
        sys.path.insert(0, str(ui_dir))

loadPaths()

import music_journal

def loadStylesheet(app: QApplication, filename: str):
    qss_path = Path(__file__).parent / "UI" / "style" / filename
    if qss_path.exists():
        app.setStyleSheet(qss_path.read_text(encoding="utf-8"))

# Loads list from file.dat into list
def loadFile(list):
    list = music_journal.LinkedList()
    file_path = Path("file.dat")

    if file_path.is_file() and file_path.stat().st_size == 0:
        print("The binary file is empty")
        return False

    outcome = music_journal.loadList(list)
    if outcome is not True:
        print("Not loaded.")
        return False

    print("Loaded!")
    return True

# Saves list to file.dat
def saveFile(list):
    outcome = music_journal.saveList(list)
    if outcome is not True:
        print("Not saved.")
        return False

    print("Saved!")
    return True





