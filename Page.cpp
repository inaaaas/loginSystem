#include "Page.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QPixmap>

Page::Page(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Main Page");

    signOutButton = new QPushButton("Sign Out");

    // QPixmap pix("/Users/ina/Qt/Docs/Qt-6.9.1/qtwebview/images/logo.png");
    // imageLabel->setPixmap(pix.scaled(200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    // imageLabel->setAlignment(Qt::AlignCenter);

    auto layout = new QVBoxLayout;
    //layout->addWidget(imageLabel);
    layout->addWidget(signOutButton);
    setLayout(layout);

    connect(signOutButton, &QPushButton::clicked, this, &Page::onSignOutClicked);
}

void Page::onSignOutClicked() {
    emit signOut();
}
