#ifndef PAGE_H
#define PAGE_H
#include <QWidget>

class QPushButton;
class QLabel;


class Page : public QWidget {
    Q_OBJECT

public:
    Page(QWidget* parent = nullptr);

signals:
    void signOut();

private slots:
    void onSignOutClicked();

private:
    QPushButton* signOutButton;
   // QLabel* imageLabel;
};

#endif // PAGE_H
