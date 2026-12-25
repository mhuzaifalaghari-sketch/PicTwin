#include "dashboard.h"
#include "Dsa.h"
#include <QPushButton>
#include "Image_hashing.h"
#include <fstream>
#include <QMessageBox>
#include <bitset>
#include <iostream>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QFileInfo>
#include <vector>
#include <system_error>


linkedlist skippedFolders;
queue* UnhashedFilesqueue = new queue;
HashMap* hashmap = new HashMap;
linkedlist* hashedFiles = new linkedlist;
bk_tree BK;

std::vector<std::string> imagePaths;
std::vector<std::vector<int>> groups;
std::vector<bool> removedFlag;
int currentGroup = 0;

struct RemovedRecord {
    int imageId;
    std::string originalPath;
    std::string removedPath;
};
std::vector<RemovedRecord> removedRecords;
Stack undoStack;

void resetScanState() {
    delete hashedFiles;
    hashedFiles = new linkedlist;
    delete hashmap;
    hashmap = new HashMap;
    delete UnhashedFilesqueue;
    UnhashedFilesqueue = new queue;
    BK.clear(BK.root);
    BK.root = nullptr;
    imagePaths.clear();
    groups.clear();
    removedFlag.clear();
    currentGroup = 0;
}
void dashboard::similarimage() {
    groups.clear();
    imagePaths.clear();
    removedFlag.clear();
    currentGroup = 0;

    int size = hashedFiles->size;
    if (size == 0) return;

    int threshold = 5;

    uint64_t* hashes = new uint64_t[size];
    std::string* paths = new std::string[size];
    std::string* mods = new std::string[size];
    hashedFiles->forbk(hashes, *hashmap);
    hashedFiles->toarray(paths, mods);

    HashMap indexMap;
    for (int i = 0; i < size; i++) {
        imagePaths.push_back(paths[i]);
        indexMap.insert(paths[i], "0", std::to_string(i));
    }
    removedFlag.assign(size, false);

    Graph graph(size);
    BKMatch* found = new BKMatch[size];

    for (int i = 0; i < size; i++) {
        int count = BK.search(hashes[i], threshold, found, size, paths[i]);
        for (int j = 0; j < count; j++) {
            Node* n = indexMap.find(found[j].Path, "0");
            if (n == nullptr) continue;
            int other = std::stoi(n->hash);
            if (other > i) {
                graph.addEdge(i, other);
            }
        }
    }

    int* label = new int[size];
    int groupCount = graph.components(label);

    std::vector<std::vector<int>> all(groupCount);
    for (int i = 0; i < size; i++) {
        all[label[i]].push_back(i);
    }
    for (int g = 0; g < groupCount; g++) {
        if (all[g].size() >= 2) {
            groups.push_back(all[g]);
        }
    }

    delete[] label;
    delete[] found;
    delete[] hashes;
    delete[] paths;
    delete[] mods;
}
void bulidbk() {
    int size = hashedFiles->size;
    if (size == 0) return;

    uint64_t* hashes = new uint64_t[size];
    std::string* paths = new std::string[size];
    std::string* mods = new std::string[size];

    hashedFiles->forbk(hashes, *hashmap);
    hashedFiles->toarray(paths, mods);

    for (int i = 0; i < size; i++) {
        BK.insert(hashes[i], paths[i]);
    }

    delete[] hashes;
    delete[] paths;
    delete[] mods;
}
void loadtoHash() {
    fstream file("cache.txt", ios::in);
    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        size_t lastSpace = line.rfind(' ');
        if (lastSpace == std::string::npos || lastSpace == 0) {
            continue;
        }
        std::string storedHash = line.substr(lastSpace + 1);

        size_t secondSpace = line.rfind(' ', lastSpace - 1);
        if (secondSpace == std::string::npos || secondSpace == 0) {
            continue;
        }
        std::string storedModTime = line.substr(secondSpace + 1, lastSpace - secondSpace - 1);
        std::string storedPath = line.substr(0, secondSpace);

        hashmap->insert(storedPath, storedModTime, storedHash);
    }

    file.close();
}
void searchFolder(fs::path& path) {
    error_code ec;
    fs::directory_iterator it(path, fs::directory_options::skip_permission_denied, ec);
    if (ec) {
        skippedFolders.Insertback(path.string(), " ");
        return;
    }

    const fs::directory_iterator end;

    for (; it != end; it.increment(ec)) {
        if (ec) {
            skippedFolders.Insertback(path.string(), " ");
            ec.clear();
            continue;
        }

        fs::path entryPath = it->path();

        if (it->is_symlink(ec)) {
            ec.clear();
            continue;
        }
        if (it->is_directory(ec)) {
            searchFolder(entryPath);
        }
        else if (it->is_regular_file(ec)) {
            if (hasAllowedExtension(entryPath)) {
                auto modTime = fs::last_write_time(entryPath, ec);
                long long modTicks = 0;
                if (!ec) {
                    modTicks = modTime.time_since_epoch().count();
                }
                else {
                    ec.clear();
                }
                if (hashmap->find(entryPath.string(), std::to_string(modTicks))) {
                    hashedFiles->Insertback(entryPath.string(), std::to_string(modTicks));
                }
                else {
                    UnhashedFilesqueue->enqueue(entryPath.string(), std::to_string(modTicks));
                }
            }
        }
    }
}

std::string toLower(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}



bool hasAllowedExtension(fs::path& p) {
    std::string ext = toLower(p.extension().string());
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".tif";
}


QString PushButtonqss() {
    return       "QPushButton {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgb(194, 62, 115), "
        "        stop:0.3 rgb(134, 57, 110), "
        "        stop:0.6 rgb(82, 54, 111), "
        "        stop:0.9 rgb(29, 53, 109));"
        "    color: #FFFFFF;"
        "    border: 1px solid rgba(255, 220, 235, 140);"
        "    border-radius: 6px;"
        "    padding: 7px 14px;"
        "    font-size: 13px;"
        "    font-weight: 600;"
        "}"
        "QPushButton:hover {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgb(210, 78, 130), "
        "        stop:0.3 rgb(150, 70, 125), "
        "        stop:0.6 rgb(98, 68, 128), "
        "        stop:0.9 rgb(40, 68, 128));"
        "}"
        "QPushButton:pressed {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgb(155, 45, 90), "
        "        stop:0.3 rgb(105, 42, 86), "
        "        stop:0.6 rgb(62, 40, 86), "
        "        stop:0.9 rgb(20, 38, 82));"
        "}"
        ;
}
QString barQSS() {
    return "QMenuBar {"
        "    background-color: rgba(18, 13, 42, 225);"
        "    color: #F3EEFA;"
        "    border-bottom: 1px solid rgba(194, 62, 115, 110);"
        "    padding: 4px 8px;"
        "    spacing: 6px;"
        "    font-size: 13px;"
        "    font-weight: 600;"
        "}"
        "QMenuBar::item {"
        "    background: transparent;"
        "    padding: 6px 14px;"
        "    border-radius: 6px;"
        "}"
        "QMenuBar::item:selected {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgba(194, 62, 115, 200), "
        "        stop:1.0 rgba(82, 54, 111, 210));"
        "    color: #FFFFFF;"
        "}"
        "QMenuBar::item:pressed {"
        "    background-color: rgba(134, 57, 110, 235);"
        "}"
        "QMenu {"
        "    background-color: rgba(20, 15, 48, 245);"
        "    color: #F3EEFA;"
        "    border: 1px solid rgba(194, 62, 115, 140);"
        "    border-radius: 8px;"
        "    padding: 6px;"
        "    font-size: 13px;"
        "}"
        "QMenu::item {"
        "    background: transparent;"
        "    padding: 8px 24px 8px 14px;"
        "    border-radius: 6px;"
        "    margin: 2px 0px;"
        "}"
        "QMenu::item:selected {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgba(194, 62, 115, 220), "
        "        stop:1.0 rgba(29, 53, 109, 220));"
        "    color: #FFFFFF;"
        "}"
        "QMenu::item:disabled {"
        "    color: rgba(200, 190, 220, 90);"
        "}"
        "QMenu::separator {"
        "    height: 1px;"
        "    background: rgba(255, 200, 230, 55);"
        "    margin: 6px 8px;"
        "}";
}




void hashpaths() {
    if (!UnhashedFilesqueue->front) {
        return;
    }

    fstream file("cache.txt", std::ios::app);

    while (UnhashedFilesqueue->front) {
        auto [path, modtime, _, _o] = UnhashedFilesqueue->dequeue();

        uint64_t hash1 = 0;
        if (!computeDHashFromPath(path, hash1)) {
            continue;
        }

        std::string bits = bitset<64>(hash1).to_string();
        hashmap->insert(path, modtime, bits);
        hashedFiles->Insertback(path, modtime);
        file << path << " " << modtime << " " << bits << endl;
    }

    file.close();
}

void dashboard::displaysameimage(dashboard* H) {
    if (imagesLayout == nullptr) {
        QWidget* area = new QWidget(H);
        QVBoxLayout* column = new QVBoxLayout(area);

        QScrollArea* scroll = new QScrollArea(area);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setStyleSheet("QScrollArea { background: transparent; } QScrollArea > QWidget > QWidget { background: transparent; }");

        QWidget* row = new QWidget(scroll);
        imagesLayout = new QHBoxLayout(row);
        scroll->setWidget(row);

        infoLabel = new QLabel(area);
        infoLabel->setAlignment(Qt::AlignCenter);
        infoLabel->setStyleSheet("color: white; font-size: 15px; font-weight: 600;");

        column->addWidget(scroll, 1);
        column->addWidget(infoLabel);
        H->Layout->addWidget(area);
    }
    showGroup(0);
}

void dashboard::showGroup(int index) {
    if (imagesLayout == nullptr) return;

    while (QLayoutItem* item = imagesLayout->takeAt(0)) {
        if (item->widget()) {
            item->widget()->hide();
            item->widget()->deleteLater();
        }
        delete item;
    }

    if (groups.empty()) {
        infoLabel->setText("No similar images found");
        return;
    }
    if (index < 0 || index >= (int)groups.size()) {
        index = 0;
    }
    currentGroup = index;

    const std::vector<int>& members = groups[currentGroup];

    BST sizeTree;
    for (int id : members) {
        if (removedFlag[id]) continue;
        std::error_code ec;
        auto fileSize = fs::file_size(fs::path(imagePaths[id]), ec);
        sizeTree.insert(ec ? 0LL : (long long)fileSize, id);
    }

    std::vector<int> order(members.size());
    int n = 0;
    sizeTree.collectAscending(order.data(), n);

    for (int k = n - 1; k >= 0; --k) {
        int id = order[k];
        QString pathText = QString::fromLocal8Bit(imagePaths[id].c_str());

        QWidget* card = new QWidget;
        card->setFixedWidth(300);
        QVBoxLayout* cardLayout = new QVBoxLayout(card);

        QLabel* picture = new QLabel(card);
        picture->setAlignment(Qt::AlignCenter);
        picture->setMinimumSize(280, 280);
        QPixmap pm(pathText);
        picture->setPixmap(pm.scaled(280, 280, Qt::KeepAspectRatio, Qt::SmoothTransformation));

        QFileInfo info(pathText);
        QString caption = info.fileName() + "\n" + QString::number(info.size() / 1024) + " KB";
        if (k == n - 1) {
            caption += "\nLargest file (suggested keep)";
        }
        QLabel* text = new QLabel(caption, card);
        text->setAlignment(Qt::AlignCenter);
        text->setWordWrap(true);
        text->setStyleSheet("color: white; font-size: 13px;");

        QPushButton* del = new QPushButton(n > 1 ? "Delete this image" : "Last copy (kept)", card);
        del->setStyleSheet(PushButtonqss());
        del->setEnabled(n > 1);
        connect(del, &QPushButton::clicked, this, [this, id]() {
            deleteImage(id);
            });

        cardLayout->addWidget(picture);
        cardLayout->addWidget(text);
        cardLayout->addWidget(del);
        imagesLayout->addWidget(card);
    }

    if (n == 0) {
        infoLabel->setText("All images in this group were removed");
    }
    else {
        infoLabel->setText(QString("Group %1 of %2   |   %3 similar images   |   largest file first")
            .arg(currentGroup + 1)
            .arg((int)groups.size())
            .arg(n));
    }
}

void dashboard::showNextGroup() {
    if (groups.empty()) return;
    showGroup((currentGroup + 1) % (int)groups.size());
}

void dashboard::deleteImage(int id) {
    if (id < 0 || id >= (int)imagePaths.size() || removedFlag[id]) return;

    if (undoStack.isFull()) {
        QMessageBox::information(this, "PicTwin", "Undo history is full.");
        return;
    }

    std::error_code ec;
    fs::path src(imagePaths[id]);
    fs::path dir = fs::current_path(ec) / "PicTwin_removed";
    ec.clear();
    fs::create_directories(dir, ec);
    ec.clear();
    fs::path dst = dir / (std::to_string(removedRecords.size()) + "_" + src.filename().string());

    fs::rename(src, dst, ec);
    if (ec) {
        ec.clear();
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
        if (!ec) {
            fs::remove(src, ec);
        }
    }
    if (ec) {
        QMessageBox::warning(this, "PicTwin", "Could not move the file to the removed folder.");
        return;
    }

    removedRecords.push_back({ id, imagePaths[id], dst.string() });
    undoStack.push((int)removedRecords.size() - 1);
    removedFlag[id] = true;
    showGroup(currentGroup);
}

void dashboard::undoLast() {
    if (undoStack.isEmpty()) {
        QMessageBox::information(this, "PicTwin", "Nothing to undo.");
        return;
    }

    int recordIndex = undoStack.peek();
    const RemovedRecord& rec = removedRecords[recordIndex];

    std::error_code ec;
    fs::rename(fs::path(rec.removedPath), fs::path(rec.originalPath), ec);
    if (ec) {
        ec.clear();
        fs::copy_file(fs::path(rec.removedPath), fs::path(rec.originalPath), fs::copy_options::overwrite_existing, ec);
        if (!ec) {
            fs::remove(fs::path(rec.removedPath), ec);
        }
    }
    if (ec) {
        QMessageBox::warning(this, "PicTwin", "Could not restore the file.");
        return;
    }

    undoStack.pop();

    if (rec.imageId >= 0 && rec.imageId < (int)imagePaths.size() && imagePaths[rec.imageId] == rec.originalPath) {
        removedFlag[rec.imageId] = false;
        for (int g = 0; g < (int)groups.size(); g++) {
            for (int member : groups[g]) {
                if (member == rec.imageId) {
                    currentGroup = g;
                }
            }
        }
    }
    showGroup(currentGroup);
}


dashboard::dashboard(QWidget* parent) : QDialog(parent) {

    Layout = new QHBoxLayout(this);
    bar = new QMenuBar(this);
    QWidget* cornerContainer = new QWidget(bar);
    QHBoxLayout* barLayout = new QHBoxLayout(cornerContainer);
    barLayout->setContentsMargins(0, 0, 0, 0);
    barLayout->setSpacing(4);

    QPushButton* Cacherelease = new QPushButton("clear cache", this);
    Cacherelease->setStyleSheet(PushButtonqss());
    barLayout->addWidget(Cacherelease);

    QPushButton* UndoButton = new QPushButton("Undo delete", this);
    UndoButton->setStyleSheet(PushButtonqss());
    barLayout->addWidget(UndoButton);

    QPushButton* NextGroup = new QPushButton("Next Group", this);
    NextGroup->setStyleSheet(PushButtonqss());
    barLayout->addWidget(NextGroup);

    bar->setFixedHeight(60);
    bar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    Folder = bar->addMenu("&Folder");
    openFolder = Folder->addAction("&open folder");

    connect(openFolder, &QAction::triggered, this, [this]() {
        QString folderPath = QFileDialog::getExistingDirectory(this, "Select Folder to Scan", QString());
        if (folderPath.isEmpty()) {
            return;
        }
        fs::path p1(folderPath.toStdString());

        resetScanState();
        loadtoHash();
        searchFolder(p1);
        hashpaths();
        bulidbk();
        similarimage();
        displaysameimage(this);
        });

    connect(NextGroup, &QPushButton::clicked, this, [this]() {
        showNextGroup();
        });

    connect(UndoButton, &QPushButton::clicked, this, [this]() {
        undoLast();
        });

    connect(Cacherelease, &QPushButton::clicked, this, [this]() {
        std::ofstream clearFile("cache.txt", std::ios::trunc);
        clearFile.close();
        QMessageBox::information(this, "PicTwin", "Cache cleared.");
        });

    bar->setStyleSheet(barQSS());

    this->setStyleSheet(
        "QDialog {"
        "background: qlineargradient("
        "x1: 0, y1: 0, x2: 1, y2: 1,"
        "stop: 0 #667eea,"
        "stop: 1 #764ba2"
        ");"
        "}"
    );

    bar->setCornerWidget(cornerContainer, Qt::TopRightCorner);
    Layout->setMenuBar(bar);
}

dashboard::~dashboard() {

}
