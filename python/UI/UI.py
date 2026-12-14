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
from PySide6.QtCore import Qt, Signal, Slot, QSize
from PySide6.QtGui import QIcon, QFont, QKeySequence, QAction

class MainWindow(QMainWindow):
    def __init__(self):
        # inheritence
        super().__init__()
        self.setWindowTitle('Journal')

        layout = QVBoxLayout()

        label1 = QLabel('Label1')
        label2 = QLabel('Label2')
        label3 = QLabel('Label3')

        for l in [label1, label2, label3]:
            layout.addWidget(l)

        self.toolBarSetup()
        self.menuSetup()

        centralWidget = QWidget()
        centralWidget.setLayout(layout)

        self.setCentralWidget(centralWidget)
    def menuSetup(self):
        menu = self.menuBar()

        UI_DIR = Path(__file__).resolve().parent
        bug_icon_path = str(UI_DIR / "Icons" / "bug.png")

        buttonAction1 = QAction(QIcon(bug_icon_path), "Bug", self)
        buttonAction1.setStatusTip("Bug Tip")
        buttonAction1.setCheckable(True)
        buttonAction1.triggered.connect(self.toolBarBugClicked)

        buttonAction2 = QAction(QIcon(bug_icon_path), "Bug", self)
        buttonAction2.setStatusTip("Bug Tip")
        buttonAction2.setCheckable(True)
        buttonAction2.triggered.connect(self.toolBarBugClicked)

        file_menu = menu.addMenu("&File")
        file_menu.addAction(buttonAction1)
        file_menu.addSeparator()
        file_menu.addAction(buttonAction2)
        
    
    def toolBarSetup(self):
        toolBar = QToolBar("Toolbar")
        toolBar.setIconSize(QSize(16, 16))
        toolBar.setToolButtonStyle(Qt.ToolButtonStyle.ToolButtonTextBesideIcon)
        self.addToolBar(toolBar)

        UI_DIR = Path(__file__).resolve().parent
        bread_icon_path = str(UI_DIR / "Icons" / "bread.png")

        buttonAction1 = QAction(QIcon(bread_icon_path), "Bread", self)
        buttonAction1.setStatusTip("Bread")
        buttonAction1.setCheckable(True)
        buttonAction1.triggered.connect(self.toolBarBugClicked)
        toolBar.addAction(buttonAction1)

    def toolBarBugClicked(self, s):
        print("Always bet on bug:", s)



