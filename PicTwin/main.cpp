#include <QMainWindow>
#include <QtWidgets/QApplication>
#include "Login.h"
#include "Signup.h"
#include <QStackedWidget>
#include "dashboard.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
	
    QMainWindow window;
	window.setWindowTitle("PicTwin");
	window.setMinimumSize(800, 600);
	window.setWindowIcon(QIcon("C:/Users/Huzaifa Laghari/Desktop/PicTwin/PicTwin/121186.png"));
	

	QStackedWidget* stackedWidget = new QStackedWidget(&window);
	window.setCentralWidget(stackedWidget);

	LoginPage* LoginPae = new LoginPage();
	LoginForm* LoginFrm = new LoginForm();
	LoginPae->Layout->addWidget(LoginFrm->card,0,Qt::AlignCenter);

	SignUpPage* SignUpPge = new SignUpPage();
	SignUpForm* SinhupFrm = new SignUpForm();
	SignUpPge->Layout->addWidget(SinhupFrm->card, 0, Qt::AlignCenter);

	stackedWidget->addWidget(LoginPae);//0
	stackedWidget->setCurrentWidget(LoginPae);
	stackedWidget->addWidget(SignUpPge);//1

	//making it just to check :
	dashboard* Loginaft = new dashboard();
	stackedWidget->addWidget(Loginaft);//2


	// if login is successful then we change the page 
	QObject::connect(LoginFrm, &LoginForm::checkLoginsuccesful, [stackedWidget]() {
		stackedWidget->setCurrentIndex(2);
	});
	// no account
	QObject::connect(LoginFrm, &LoginForm::noAccount, [stackedWidget]() {
		stackedWidget->setCurrentIndex(1);
	});

	// signup succesful:
	QObject::connect(SinhupFrm, &SignUpForm::setSignupsuccesful, [stackedWidget]() {
		stackedWidget->setCurrentIndex(0);
		});



	

    window.show();


    return app.exec();
}
