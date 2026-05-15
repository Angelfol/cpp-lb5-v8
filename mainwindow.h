#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "contact.h"

#include <QMainWindow>
#include <QString>
#include <memory>
#include <vector>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QScrollArea;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void addContact();
    void deleteSelectedContact();
    void applyFilter();
    void onListSelectionChanged();
    void loadFromJson();
    void saveToJson();
    void newAddressBook();

private:
    void buildUi();
    void showContactDetail(int contactIndex);
    void clearDetailWidget();
    void refreshList(int preferredContactIndex = -1);
    void selectContactInList(int contactIndex);
    bool readJsonFile(const QString &path);
    bool writeJsonFile(const QString &path);

    QLineEdit *searchEdit_ = nullptr;
    QComboBox *filterTypeCombo_ = nullptr;
    QListWidget *contactList_ = nullptr;
    QComboBox *newTypeCombo_ = nullptr;
    QLabel *detailTitle_ = nullptr;
    QScrollArea *detailArea_ = nullptr;

    std::vector<std::unique_ptr<Contact>> contacts_;
    int currentContactIndex_ = -1;
    QString currentFilePath_;
};
#endif // MAINWINDOW_H
