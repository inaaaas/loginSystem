#include "SignUpWindow.h"
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

SignUpWindow::SignUpWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("SignUp");

    firstNameEdit = new QLineEdit;
    lastNameEdit = new QLineEdit;
    usernameEdit = new QLineEdit;
    mailEdit = new QLineEdit;
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);

    signUpButton = new QPushButton("Sign up");

    QFormLayout* form = new QFormLayout;
    form->addRow("First name:", firstNameEdit);
    form->addRow("Last name:", lastNameEdit);
    form->addRow("Username:", usernameEdit);
    form->addRow("Email", mailEdit);
    form->addRow("Password:", passwordEdit);

    QVBoxLayout* layout = new QVBoxLayout;
    layout->addLayout(form);
    layout->addWidget(signUpButton);
    setLayout(layout);

    connect(signUpButton, &QPushButton::clicked, this, &SignUpWindow::onSignUpClicked);

}

void SignUpWindow::onSignUpClicked() {
    if (firstNameEdit->text().isEmpty() ||
        lastNameEdit->text().isEmpty() ||
        usernameEdit->text().isEmpty() ||
        mailEdit->text().isEmpty() ||
        passwordEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Incomplete", "Please fill all fields.");
        return;
    }

    emit signedUp(usernameEdit->text(), passwordEdit->text());
}
