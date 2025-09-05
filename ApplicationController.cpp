#include "ApplicationController.h"
#include "SignUpWindow.h"
#include "LoginWindow.h"
#include "Page.h"

ApplicationController::ApplicationController(QObject* parent)
    : QObject(parent), signUpWindow(nullptr), loginWindow(nullptr), page(nullptr) {}

void ApplicationController::start() {
    signUpWindow = new SignUpWindow();
    QObject::connect(signUpWindow, &SignUpWindow::signedUp, this, &ApplicationController::onSignedUp);
    signUpWindow->show();
}

void ApplicationController::onSignedUp(const QString& username, const QString& password) {
    savedUsername = username;
    savedPassword = password;

    signUpWindow->close();
    delete signUpWindow;
    signUpWindow = nullptr;

    loginWindow = new LoginWindow(savedUsername, savedPassword);
    QObject::connect(loginWindow, &LoginWindow::loginSuccess, this, &ApplicationController::onLoggedIn);
    loginWindow->show();
}

void ApplicationController::onLoggedIn() {
    loginWindow->close();
    delete loginWindow;
    loginWindow = nullptr;

    page = new Page();
    QObject::connect(page, &Page::signOut, this, &ApplicationController::onSignedOut);
    page->show();
}

void ApplicationController::onSignedOut() {
    page->close();
    delete page;
    page = nullptr;

    loginWindow = new LoginWindow(savedUsername, savedPassword);
    QObject::connect(loginWindow, &LoginWindow::loginSuccess, this, &ApplicationController::onLoggedIn);
    loginWindow->show();
}
