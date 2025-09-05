#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H
#include <QWidget>

class QLineEdit;
class QPushButton;

class LoginWindow : public QWidget {
    Q_OBJECT

public:
    LoginWindow(const QString& username, const QString& password, QWidget* parent = nullptr);

signals:
    void loginSuccess();

private slots:
    void onLoginClicked();

private:
    QString validUsername;
    QString validPassword;
    QLineEdit* usernameEdit;
    QLineEdit* passwordEdit;
    QPushButton* loginButton;
};

#endif // LOGINWINDOW_H
