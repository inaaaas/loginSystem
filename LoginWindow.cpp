#include "LoginWindow.h"
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

LoginWindow::LoginWindow(const QString& username, const QString& password, QWidget* parent)
    : QWidget(parent), validUsername(username), validPassword(password) {

    setWindowTitle("Log in");

    usernameEdit = new QLineEdit;
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);

    loginButton = new QPushButton("Login");

    QFormLayout* form = new QFormLayout;
    form->addRow("Username:", usernameEdit);
    form->addRow("Password:", passwordEdit);

    QVBoxLayout* layout = new QVBoxLayout;
    layout->addLayout(form);
    layout->addWidget(loginButton);
    setLayout(layout);

    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
}

void LoginWindow::onLoginClicked() {
    if (usernameEdit->text() == validUsername && passwordEdit->text() == validPassword) {
        emit loginSuccess();
    } else {
        QMessageBox::warning(this, "Failed", "Incorrect username or password.");
    }
}
