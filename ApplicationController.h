#ifndef APPLICATIONCONTROLLER_H
#define APPLICATIONCONTROLLER_H
#include <QObject>

class SignUpWindow;
class LoginWindow;
class Page;

class ApplicationController : public QObject {
    Q_OBJECT;
public:
    ApplicationController(QObject* parent = nullptr);
    void start();

private slots:
    void onSignedUp(const QString& username, const QString& password);
    void onLoggedIn();
    void onSignedOut();

private:
    SignUpWindow* signUpWindow;
    LoginWindow* loginWindow;
    Page* page;

    QString savedUsername;
    QString savedPassword;
};


#endif // APPLICATIONCONTROLLER_H
