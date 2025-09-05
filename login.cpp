#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFormLayout>

QString g_username;
QString g_password;


int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget signUpWindow;
    signUpWindow.setWindowTitle("Sign Up");

    QLineEdit* firstNameEdit = new QLineEdit;
    QLineEdit* lastNameEdit = new QLineEdit;
    QLineEdit* usernameEdit = new QLineEdit;
    QLineEdit* mailEdit = new QLineEdit;
    QLineEdit* passwordEdit = new QLineEdit;

    passwordEdit->setEchoMode(QLineEdit::Password);

    QPushButton* signUpButton = new QPushButton("Sign Up");

    QFormLayout* form = new QFormLayout;
    form->addRow("First name:", firstNameEdit);
    form->addRow("Last name: ", lastNameEdit);
    form->addRow("Username: ", usernameEdit);
    form->addRow("Email:", mailEdit);
    form->addRow("Password:", passwordEdit);


    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addLayout(form);
    mainLayout->addWidget(signUpButton);


    signUpWindow.setLayout(mainLayout);
    signUpWindow.resize(500, 250);
    signUpWindow.show();



    QWidget logInWindow;
    logInWindow.setWindowTitle("LogIn");

    QLineEdit* usernameLogEdit = new QLineEdit;
    QLineEdit* passwordLogEdit = new QLineEdit;
    passwordLogEdit->setEchoMode(QLineEdit::Password);

    QPushButton* logInButton = new QPushButton("Login");

    QFormLayout* formLogin = new QFormLayout;
    formLogin->addRow("Username:", usernameLogEdit);
    formLogin->addRow("Password: ", passwordLogEdit);

    QVBoxLayout* layoutLogin = new QVBoxLayout;
    layoutLogin->addLayout(formLogin);
    layoutLogin->addWidget(logInButton);

    logInWindow.setLayout(layoutLogin);
    logInWindow.resize(450, 200);
    logInWindow.hide();

    QObject::connect(signUpButton, &QPushButton::clicked, [&](){
        if (firstNameEdit->text().isEmpty() ||
            lastNameEdit->text().isEmpty() ||
            usernameEdit->text().isEmpty() ||
            mailEdit->text().isEmpty() ||
            passwordEdit->text().isEmpty()) {
            QMessageBox::warning(&signUpWindow, "Incomplete", "Please fill all fields.");
            return;
        }
        g_username = usernameEdit->text();
        g_password = passwordEdit->text();

        signUpWindow.hide();
        logInWindow.show();
    });


    QObject::connect(logInButton, &QPushButton::clicked, [&](){
        if (usernameLogEdit->text() == g_username &&
            passwordLogEdit->text() == g_password) {
            QMessageBox::information(&logInWindow, "Success", "Login successful!");
            logInWindow.close();
        } else {
            QMessageBox::warning(&logInWindow, "Failed", "Incorrect username or password.");
        }
    });


    return app.exec();
}

