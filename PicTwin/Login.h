#ifndef LOGIN_H
#define LOGIN_H
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDialog>
#include <QLinearGradient>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QSettings>
#include <QString>
#include <QWidget>
#include <QPainter>
#include <QPainterPath>





class LoginForm : public QDialog{
	Q_OBJECT
signals:
	void noAccount();
	void checkLoginsuccesful();

public:
	QWidget* widgets;
	QLineEdit* username;
	QLineEdit* password;

	QPushButton* login;
	QPushButton* signup;
	QFrame* card;
	QLabel* NOAccoutn;
	QLabel* loginNotsuccesful;

	QVBoxLayout* LayoutForm;

	QVBoxLayout* cardLayout;

	LoginForm(QWidget* parent = nullptr);
	~LoginForm();

	void checkCredientials();

	

	QString lineEditQSS();
	QString pushButtonQSS();
	QString Getusername;
	QString GetPassword;




};
class LoginPage :public QWidget {
	Q_OBJECT
public:
	LoginPage(QWidget* parent = nullptr);
	~LoginPage();

	QLinearGradient Gradient;
	QPen pen;
	QLabel* statustlabel;
	QVBoxLayout* Layout;
	void setSignupsuccesful();
	void paintEvent(QPaintEvent* event)override;


};

#endif 

