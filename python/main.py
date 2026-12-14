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

from UI.UI import MainWindow

def load_stylesheet(app: QApplication, filename: str):
    qss_path = Path(__file__).parent / "UI" / "style" / filename
    if qss_path.exists():
        app.setStyleSheet(qss_path.read_text(encoding="utf-8"))

app = QApplication() 

load_stylesheet(app, "style.qss")

window = MainWindow()
window.show()

app.exec()