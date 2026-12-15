import sys
from pathlib import Path
from PySide6.QtWidgets import (
    QApplication,
    QMainWindow,
    QWidget,
    QVBoxLayout,
    QListWidget,
    QHBoxLayout,
    QPushButton,
    QLabel,
    QLineEdit,
    QStatusBar,
    QToolBar,
    QInputDialog
)
from PySide6.QtCore import Qt, Signal, Slot, QSize
from PySide6.QtGui import QIcon, QFont, QKeySequence, QAction

from setup import loadFile
import music_journal

class MainWindow(QMainWindow):
    def __init__(self, data):
        # inheritence
        super().__init__()
        # load file
        self.data = data
        outcome = loadFile(data)
        # setting veriables
        self.setWindowTitle('Bugnal')
        # central container
        self.centralContainer = QWidget()
        # central layout setup
        self.centralLayout = QVBoxLayout(self.centralContainer)
        self.centralLayout.setContentsMargins(0, 0, 0, 0)
        self.centralLayout.setSpacing(0)
        # list widget created, contained in central container
        self.listWidget = QListWidget()
        # menu bar setup
        self.menuBar = self.menuSetup()
        # vert tool bar setup
        self.vertToolBar = self.vertToolBarSetup()
        # horiz tool bar setup
        self.horizToolBar = self.horizToolBarSetup()
        # add horiz tool bar to central layout
        self.centralLayout.addWidget(self.horizToolBar)

        self.refreshList()

        self.listWidget.currentTextChanged.connect(self.toolBarBugClicked)
        self.centralLayout.addWidget(self.listWidget)

        self.centralContainer.setLayout(self.centralLayout)
        self.setCentralWidget(self.centralContainer)

    def refreshList(self):
        self.listWidget.clear()
        print("Linked list size:", self.data.get_size())
        for i in range(self.data.get_size()):
            print("Getting artist at index:", i)

            artist = self.data.get_artist_by_index(i)
            print("Artist object:", artist)
            if artist is not None:
                print("Getting artist name...")
                name = artist.get_name()
                print("Artist name:", name)
                self.listWidget.addItem(name)

    # sets up menu. returns menu
    def menuSetup(self):
        menu = self.menuBar()

        openButton = QAction("Open", self)
        openButton.setStatusTip("Open file")
        openButton.triggered.connect(self.toolBarBugClicked)

        closeButton = QAction("Close", self)
        closeButton.setStatusTip("Close current file")
        closeButton.triggered.connect(self.toolBarBugClicked)

        saveButton = QAction("Save", self)
        saveButton.setStatusTip("Save file")
        saveButton.triggered.connect(self.toolBarBugClicked)

        saveAsButton = QAction("Save as", self)
        saveAsButton.setStatusTip("Save as new file")
        saveAsButton.triggered.connect(self.toolBarBugClicked)

        file_menu = menu.addMenu("&File")
        file_menu.addAction(openButton)
        file_menu.addAction(closeButton)
        file_menu.addSeparator()
        file_menu.addAction(saveButton)
        file_menu.addAction(saveAsButton)

        file_menu = menu.addMenu("&Edit")

        file_menu = menu.addMenu("&View")

        file_menu = menu.addMenu("&Bug")

        return menu
    
    # sets up horizontal top toolbar. returns toolbar
    def horizToolBarSetup(self):
        toolBar = QToolBar("Toolbar")
        toolBar.setIconSize(QSize(16, 16))
        toolBar.setMovable(False)
        toolBar.setToolButtonStyle(Qt.ToolButtonStyle.ToolButtonTextBesideIcon)
        self.addToolBar(Qt.ToolBarArea.TopToolBarArea, toolBar)

        UI_DIR = Path(__file__).resolve().parent
        bread_icon_path = str(UI_DIR / "icons" / "bread.png")
        UI_DIR = Path(__file__).resolve().parent
        bug_icon_path = str(UI_DIR / "icons" / "bug.png")

        # Temporary
        hideAction = QAction(QIcon(bread_icon_path), "Hide", self)
        hideAction.setStatusTip("Hide Action")
        hideAction.triggered.connect(self.toolBarBugClicked)
        toolBar.addAction(hideAction)

        return toolBar

    # sets up vert toolBar. returns toolBar
    def vertToolBarSetup(self):
        toolBar = QToolBar("Toolbar")
        toolBar.setIconSize(QSize(16, 16))
        toolBar.setMovable(False)
        toolBar.setToolButtonStyle(Qt.ToolButtonStyle.ToolButtonTextBesideIcon)
        self.addToolBar(Qt.ToolBarArea.LeftToolBarArea, toolBar)

        UI_DIR = Path(__file__).resolve().parent
        bread_icon_path = str(UI_DIR / "icons" / "bread.png")
        UI_DIR = Path(__file__).resolve().parent
        bug_icon_path = str(UI_DIR / "icons" / "bug.png")

        # Add new artist to journal
        addArtistAction = QAction(QIcon(bread_icon_path), "Add Artist", self)
        addArtistAction.setStatusTip("Add new artist")
        addArtistAction.triggered.connect(
            lambda: self.prompt(
            "Add Artist",
            "Please enter artist name",
            self.refreshList,
            lambda name: self.data.add_artist(name)
            )
        )
        toolBar.addAction(addArtistAction)

        # Add new album to journal
        addAlbumAction = QAction(QIcon(bread_icon_path), "Add Album", self)
        addAlbumAction.setStatusTip("Add new album")
        addAlbumAction.triggered.connect(self.toolBarBugClicked)
        toolBar.addAction(addAlbumAction)

        # Search for artist
        searcArtistAction = QAction(QIcon(bread_icon_path), "Search Artist", self)
        searcArtistAction.setStatusTip("Search for artist")
        searcArtistAction.triggered.connect(self.toolBarBugClicked)
        toolBar.addAction(searcArtistAction)

        # Search for album
        searcAlbumAction = QAction(QIcon(bread_icon_path), "Search Album", self)
        searcAlbumAction.setStatusTip("Search for album")
        searcAlbumAction.triggered.connect(self.toolBarBugClicked)
        toolBar.addAction(searcAlbumAction)

        return toolBar

    # dumb print function
    def toolBarBugClicked(self, s):
        print("Always bet on bug:", s)

    def prompt(self, title, question, on_complete=lambda: None, add_data=lambda text: None):
        text, ok = QInputDialog.getText(self, title, question)
        print(ok)
        print(text)
        if ok and text.strip():
            add_data(text.strip())
            on_complete()



