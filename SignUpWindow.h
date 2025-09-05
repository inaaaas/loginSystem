#ifndef SIGNUPWINDOW_H
#define SIGNUPWINDOW_H
#include <QWidget>

class QLineEdit;
class QPushButton;

class SignUpWindow : public QWidget {
    Q_OBJECT
public:
    SignUpWindow(QWidget* parent = nullptr);

signals:
    void signedUp(const QString& username, const QString& password);

private slots:
    void onSignUpClicked();

private:
    QLineEdit* firstNameEdit;
    QLineEdit* lastNameEdit;
    QLineEdit* usernameEdit;
    QLineEdit* mailEdit;
    QLineEdit* passwordEdit;
    QPushButton* signUpButton;
};

#endif // SIGNUPWINDOW_H
