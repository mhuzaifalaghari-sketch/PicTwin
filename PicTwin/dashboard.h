#ifndef DASHBOARD_H
#define DASHBOARD_H
#include <QMenuBar>
#include <QAction>
#include <QFileDialog>
#include <QMenu>
#include <filesystem>
#include <cctype>
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
using namespace std;
namespace fs = filesystem;

class dashboard : public QDialog {
public:
	QWidget* widget;
	QHBoxLayout* Layout;

	QMenuBar* bar;
	QMenu* Folder;
	QAction* openFolder;
	QPushButton* DeleteLeft;
	QPushButton* DeleteRight;

	QLabel* leftImage = nullptr;
	QLabel* rightImage = nullptr;
	QLabel* infoLabel = nullptr;
	QHBoxLayout* imagesLayout = nullptr;

	dashboard(QWidget* parent = nullptr);
	void similarimage();
	void displaysameimage(dashboard* H);
	void showGroup(int index);
	void showNextGroup();
	void deleteImage(int id);
	void undoLast();


	~dashboard();
};


bool hasAllowedExtension(fs::path& p);
void searchFolder(fs::path& path);
std::string toLower(std::string s);

void loadtoHash();


#endif