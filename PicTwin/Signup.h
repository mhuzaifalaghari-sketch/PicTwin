#ifndef SIGNUP_H
#define SIGNUP_H
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton> 
#include <QVBoxLayout>
#include <QPainterPath>
#include <QPainter>
#include <QMessageBox>




class SignUpForm : public QWidget {
    Q_OBJECT
signals:
	void setSignupsuccesful();
public:
	QWidget* widgets;
	QLineEdit* ConfirmPassword;
	QLineEdit* username;
	QLineEdit* Confirmusername;
	QLineEdit* password;


	QPushButton* signup;
	QFrame* card;
	QLabel* NOAccoutn;
	QLabel* loginNotsuccesful;

	QVBoxLayout* LayoutForm;

	QVBoxLayout* cardLayout;


	void addCredientials(QString username ,QString password);



	QString lineEditQSS();
	QString pushButtonQSS();
	QString Getusername;
	QString GetConfirmusername;
	QString GetConfirmPassword;
	QString GetPassword;





    SignUpForm(QWidget* parent = nullptr);
	~SignUpForm();
};




class SignUpPage : public QWidget {
    Q_OBJECT

public:

	QLinearGradient Gradient;
	QPen pen;
	QLabel* statustlabel;
	QVBoxLayout* Layout;
	void paintEvent(QPaintEvent* event)override;


    SignUpPage(QWidget* parent = nullptr);
	~SignUpPage();
};

#endif 

