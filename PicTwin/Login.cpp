#include "Login.h"
#include <QPainter>
#include <QFrame>
#include <fstream>
#include <QMessageBox>
#include <iostream>

LoginPage::LoginPage(QWidget* parent) : QWidget(parent){
    Gradient.setStart(0, 0);
    Gradient.setFinalStop(width(), 0);
    //QColor(0, 0, 0)
    Gradient.setColorAt(0.0, QColor(194, 62, 115));  
    Gradient.setColorAt(0.3, QColor(134, 57, 110));
    Gradient.setColorAt(0.6, QColor(82, 54, 111));
    Gradient.setColorAt(0.9, QColor(29, 53, 109));
    pen.setColor(QColor(255, 180, 255, 180));
    pen.setWidth(2);
    Layout = new QVBoxLayout(this);
    statustlabel = new QLabel(this);
    statustlabel->setStyleSheet(
        "QLabel {"
        "    color: rgba(255, 180, 255, 180);"
        "    font-size: 18px;"
        "    font-weight: bold;"
        "    background: transparent;"
        "}"
    );
    statustlabel->setAlignment(Qt::AlignCenter);
    statustlabel->setVisible(false);
    Layout->addWidget(statustlabel);

    setWindowTitle("Login Page");
}




void LoginPage::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    QPainterPath Paint;
    painter.setRenderHint(QPainter::Antialiasing);
    Paint.moveTo(0, 0);
    painter.fillRect(rect(), Gradient);
    painter.setPen(pen);


    Paint.moveTo(-100, height() * 0.75);
    Paint.cubicTo(
        width() * 0.20, height() * 0.10,
        width() * 0.45, height() * 1.00,
        width() * 0.90, height() * 0.45);
    painter.drawPath(Paint);

    Paint.moveTo(-50, height() * 0.85);
    Paint.cubicTo(
        width() * 0.25, height() * 0.20,
        width() * 0.55, height() * 1.10,
        width() * 1.10, height() * 0.60);
    painter.drawPath(Paint);

    Paint.moveTo(width() * 0.05, height());
    Paint.cubicTo(
        width() * 0.35, height() * 0.40,
        width() * 0.65, height() * 1.20,
        width(), height() * 0.70);
    painter.drawPath(Paint);


    Paint.moveTo(width() * 0.05, height());
    Paint.cubicTo(
        width() * 0.40, height() * 0.50,
        width() * 0.75, height() * 1.10,
        width(), height() * 0.85);
    painter.drawPath(Paint);

    QFont font("Arial", 40, QFont::Bold);
    painter.setFont(font);
    painter.drawText(width() * 1 / 20, height() * 1 / 3, "PicTwin");


    QFont subFont("Arial", 10);
    painter.setFont(subFont);
    painter.drawText(width() * 1 / 20, (height() * 1 / 3) + 50, "A Similar image finder");
}
QString LoginForm::lineEditQSS(){
    return "QLineEdit {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgba(194, 62, 115, 75), "
        "        stop:0.3 rgba(134, 57, 110, 115), "
        "        stop:0.6 rgba(82, 54, 111, 155), "
        "        stop:0.9 rgba(29, 53, 109, 195));"
        "    color: #FFFFFF;"
        "    border: 1px solid rgba(255, 220, 235, 130);"
        "    border-radius: 6px;"
        "    padding: 7px 10px;"
        "    font-size: 13px;"
        "}"
        "QLineEdit:focus {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "        stop:0.0 rgba(194, 62, 115, 110), "
        "        stop:0.3 rgba(134, 57, 110, 145), "
        "        stop:0.6 rgba(82, 54, 111, 185), "
        "        stop:0.9 rgba(29, 53, 109, 225));"
        "    border: 1px solid rgba(255, 235, 245, 220);"
        "}";

}
QString LoginForm::pushButtonQSS() {
    return  "QPushButton {"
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
    "}";

}
void LoginForm::checkCredientials() {
  
    std::fstream file("credentials.txt", std::ios::in);
    
	Getusername = username->text();
	GetPassword = password->text();
	if (Getusername.isEmpty() || GetPassword.isEmpty()) {
		QMessageBox messageBox;
		messageBox.setWindowTitle("Login Failed");
		messageBox.setText("Please enter both username and password.");
		messageBox.setIcon(QMessageBox::Warning);
		messageBox.setStyleSheet(
			"QMessageBox {"
			"    background-color: rgba(25, 18, 68, 155);"
			"}"
		);
		messageBox.exec();
		return;
	}
    while(file) {

		std::string storedUsername, storedPassword;
		file >> storedUsername >> storedPassword;

		if (storedUsername == Getusername.toStdString() && storedPassword == GetPassword.toStdString()) {
			
			emit  checkLoginsuccesful(); 

           
            file.close();

         
			return;
		}
  
    } 

   
    QMessageBox messageBox;
	messageBox.setWindowTitle("Login Failed");
	messageBox.setText("Increct possword Login not successful.\n Sign up if No accout");
	messageBox.setIcon(QMessageBox::Warning);
    messageBox.setStyleSheet(
        "QMessageBox {"
        "    background-color: rgba(25, 18, 68, 155);"
        "}"
    );
	messageBox.exec();
   
    file.close();

}

LoginForm::LoginForm(QWidget* parent) : QDialog(parent) {

	card = new QFrame(this);
	card->setFixedSize(500, 400);
	card->setStyleSheet(
        "QFrame {"
        "    background-color: rgba(25, 18, 68, 155);"
        "    border: 2px solid rgba(255, 180, 255, 180);"
        "    border-radius: 16px;"
        "}"
	);

    cardLayout = new QVBoxLayout(card);

    username = new QLineEdit(this);
    username->setPlaceholderText("Username");

    password = new QLineEdit(this);
    password->setPlaceholderText("Password");
    password->setEchoMode(QLineEdit::Password);

    login = new QPushButton("Login", this);
    signup = new QPushButton("Sign Up", this);

    QLabel* NOAccoutn = new QLabel("No account? Sign up now!", this);
    QLabel* loginNotsuccesful = new QLabel("Login not successful. Please try again.", this);

    loginNotsuccesful->setStyleSheet("QLabel { color: red; }");
    loginNotsuccesful->setVisible(false);

    username->setStyleSheet(lineEditQSS());
    password->setStyleSheet(lineEditQSS());


	login->setStyleSheet(pushButtonQSS());
    signup->setStyleSheet(pushButtonQSS());

    cardLayout->setContentsMargins(32, 28, 32, 28);
    cardLayout->setSpacing(12);
    cardLayout->addWidget(username);
    cardLayout->addWidget(password);
    cardLayout->addWidget(login);
    cardLayout->addWidget(signup);
 
    connect(login, &QPushButton::clicked, this , [=]() {
        checkCredientials();
    });
	connect(signup, &QPushButton::clicked, this, [=]() {
        emit noAccount();
		});

}
LoginForm::~LoginForm() {
    
}



void LoginPage::setSignupsuccesful() {
	statustlabel->setText("Signup successful! Please log in.");
	statustlabel->setVisible(true);
}




LoginPage::~LoginPage() {
	delete Layout;
	delete statustlabel;
}