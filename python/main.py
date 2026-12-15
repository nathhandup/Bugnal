import sys
from pathlib import Path
from PySide6.QtWidgets import (
    QApplication,
    QMainWindow,
    QWidget,
    QVBoxLayout,
    QHBoxLayout,
    QPushButton,
    QLabel,
    QLineEdit,
    QStatusBar,
    QToolBar
)
from PySide6.QtCore import Qt, Signal, Slot
from PySide6.QtGui import QIcon, QFont, QKeySequence, QAction

# pull functions out of main and put utils.py in the same directory for ease?

from setup import loadPaths, loadStylesheet, loadFile, saveFile
loadPaths()
from music_journal import LinkedList

from UI import MainWindow

app = QApplication() 
loadStylesheet(app, "style.qss")
list = LinkedList()
window = MainWindow(list)
window.show()
app.exec()

saveFile(list)