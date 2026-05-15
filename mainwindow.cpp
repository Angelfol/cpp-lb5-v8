#include "mainwindow.h"

#include "contactfactory.h"

#include <QComboBox>
#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
    refreshList();
}

void MainWindow::buildUi()
{
    setWindowTitle("Contact Editor");
    resize(1100, 650);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(8, 8, 8, 8);
    rootLayout->setSpacing(8);

    QWidget *leftPanel = new QWidget(central);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(8);

    searchEdit_ = new QLineEdit(leftPanel);
    searchEdit_->setPlaceholderText("Search by name or info");

    filterTypeCombo_ = new QComboBox(leftPanel);
    filterTypeCombo_->addItem("All");
    for (const QString &type : ContactFactory::supportedTypes()) {
        filterTypeCombo_->addItem(type);
    }

    contactList_ = new QListWidget(leftPanel);
    contactList_->setSelectionMode(QAbstractItemView::SingleSelection);

    newTypeCombo_ = new QComboBox(leftPanel);
    newTypeCombo_->addItems(ContactFactory::supportedTypes());

    QPushButton *addButton = new QPushButton("Add Contact", leftPanel);
    QPushButton *deleteButton = new QPushButton("Delete Selected", leftPanel);

    leftLayout->addWidget(searchEdit_);
    leftLayout->addWidget(filterTypeCombo_);
    leftLayout->addWidget(contactList_, 1);
    leftLayout->addWidget(newTypeCombo_);
    leftLayout->addWidget(addButton);
    leftLayout->addWidget(deleteButton);

    QWidget *rightPanel = new QWidget(central);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(8);

    QWidget *fileButtonsRow = new QWidget(rightPanel);
    QHBoxLayout *fileRowLayout = new QHBoxLayout(fileButtonsRow);
    fileRowLayout->setContentsMargins(0, 0, 0, 0);
    fileRowLayout->setSpacing(8);

    QPushButton *newButton = new QPushButton("New", fileButtonsRow);
    QPushButton *loadButton = new QPushButton("Load JSON", fileButtonsRow);
    QPushButton *saveButton = new QPushButton("Save JSON", fileButtonsRow);
    fileRowLayout->addWidget(newButton);
    fileRowLayout->addWidget(loadButton);
    fileRowLayout->addWidget(saveButton);
    fileRowLayout->addStretch();

    detailTitle_ = new QLabel("Select a contact to view and edit details", rightPanel);

    detailArea_ = new QScrollArea(rightPanel);
    detailArea_->setWidgetResizable(true);

    rightLayout->addWidget(fileButtonsRow);
    rightLayout->addWidget(detailTitle_);
    rightLayout->addWidget(detailArea_, 1);

    rootLayout->addWidget(leftPanel, 1);
    rootLayout->addWidget(rightPanel, 2);

    connect(searchEdit_, &QLineEdit::textChanged, this, &MainWindow::applyFilter);
    connect(filterTypeCombo_, &QComboBox::currentTextChanged, this, [this](const QString &) { applyFilter(); });
    connect(contactList_, &QListWidget::itemSelectionChanged, this, &MainWindow::onListSelectionChanged);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addContact);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedContact);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadFromJson);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveToJson);
    connect(newButton, &QPushButton::clicked, this, &MainWindow::newAddressBook);

    statusBar()->showMessage("Ready");
}

void MainWindow::addContact()
{
    const QString typeName = newTypeCombo_->currentText();
    std::unique_ptr<Contact> newContact = ContactFactory::createEmpty(typeName);
    if (!newContact) {
        QMessageBox::warning(this, "Unsupported Type", "Cannot create contact for selected type.");
        return;
    }

    contacts_.push_back(std::move(newContact));
    const int newIndex = static_cast<int>(contacts_.size()) - 1;
    refreshList(newIndex);
    statusBar()->showMessage(QString("Added %1 contact").arg(typeName), 2500);
}

void MainWindow::deleteSelectedContact()
{
    if (currentContactIndex_ < 0 || currentContactIndex_ >= static_cast<int>(contacts_.size())) {
        return;
    }

    const QString deletedName = contacts_[currentContactIndex_]->getName();
    contacts_.erase(contacts_.begin() + currentContactIndex_);
    currentContactIndex_ = -1;
    clearDetailWidget();
    refreshList();
    statusBar()->showMessage(QString("Deleted contact: %1").arg(deletedName), 2500);
}

void MainWindow::applyFilter()
{
    refreshList(currentContactIndex_);
}

void MainWindow::onListSelectionChanged()
{
    const QList<QListWidgetItem *> items = contactList_->selectedItems();
    if (items.isEmpty()) {
        currentContactIndex_ = -1;
        clearDetailWidget();
        return;
    }

    const int index = items.first()->data(Qt::UserRole).toInt();
    currentContactIndex_ = index;
    showContactDetail(index);
}

void MainWindow::loadFromJson()
{
    const QString path = QFileDialog::getOpenFileName(this, "Load Contacts", QString(), "JSON (*.json)");
    if (path.isEmpty()) {
        return;
    }

    if (readJsonFile(path)) {
        currentFilePath_ = path;
        refreshList();
        statusBar()->showMessage(QString("Loaded contacts: %1").arg(path), 3000);
    }
}

void MainWindow::saveToJson()
{
    QString path = currentFilePath_;
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(this, "Save Contacts", QString(), "JSON (*.json)");
    }
    if (path.isEmpty()) {
        return;
    }

    if (writeJsonFile(path)) {
        currentFilePath_ = path;
        statusBar()->showMessage(QString("Saved contacts: %1").arg(path), 3000);
    }
}

void MainWindow::newAddressBook()
{
    if (!contacts_.empty()) {
        const QMessageBox::StandardButton answer = QMessageBox::question(
            this,
            "Create New Address Book",
            "Current contacts will be cleared. Continue?");
        if (answer != QMessageBox::Yes) {
            return;
        }
    }

    contacts_.clear();
    currentContactIndex_ = -1;
    currentFilePath_.clear();
    clearDetailWidget();
    refreshList();
    statusBar()->showMessage("Created empty address book", 2500);
}

void MainWindow::showContactDetail(int contactIndex)
{
    if (contactIndex < 0 || contactIndex >= static_cast<int>(contacts_.size())) {
        clearDetailWidget();
        return;
    }

    QWidget *detailWidget = contacts_[contactIndex]->createDetailWidget();
    detailArea_->setWidget(detailWidget);
    detailTitle_->setText(QString("%1 (%2)")
                              .arg(contacts_[contactIndex]->getName(), contacts_[contactIndex]->typeName()));
}

void MainWindow::clearDetailWidget()
{
    QWidget *oldWidget = detailArea_->takeWidget();
    delete oldWidget;
    detailTitle_->setText("Select a contact to view and edit details");
}

void MainWindow::refreshList(int preferredContactIndex)
{
    const QString query = searchEdit_->text().trimmed();
    const QString requiredType = filterTypeCombo_->currentText();

    contactList_->clear();
    for (int i = 0; i < static_cast<int>(contacts_.size()); ++i) {
        const Contact *contact = contacts_[i].get();
        const bool matchesType = (requiredType == "All") || (contact->typeName() == requiredType);
        const bool matchesQuery = query.isEmpty()
                                  || contact->getName().contains(query, Qt::CaseInsensitive)
                                  || contact->getContactInfo().contains(query, Qt::CaseInsensitive);

        if (!matchesType || !matchesQuery) {
            continue;
        }

        QListWidgetItem *item = new QListWidgetItem(
            contact->getIcon(), QString("%1 | %2").arg(contact->getName(), contact->getContactInfo()));
        item->setData(Qt::UserRole, i);
        contactList_->addItem(item);
    }

    if (contactList_->count() == 0) {
        currentContactIndex_ = -1;
        clearDetailWidget();
        return;
    }

    selectContactInList(preferredContactIndex);
}

void MainWindow::selectContactInList(int contactIndex)
{
    for (int i = 0; i < contactList_->count(); ++i) {
        QListWidgetItem *item = contactList_->item(i);
        if (item && item->data(Qt::UserRole).toInt() == contactIndex) {
            contactList_->setCurrentItem(item);
            return;
        }
    }

    contactList_->setCurrentRow(0);
}

bool MainWindow::readJsonFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Read Error", QString("Cannot open file: %1").arg(path));
        return false;
    }

    const QByteArray raw = file.readAll();
    file.close();

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(raw, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        QMessageBox::critical(this, "Format Error", QString("Invalid JSON: %1").arg(parseError.errorString()));
        return false;
    }

    const QJsonArray contactsArray = doc.object().value("contacts").toArray();
    std::vector<std::unique_ptr<Contact>> loaded;
    loaded.reserve(contactsArray.size());
    for (const QJsonValue &entry : contactsArray) {
        if (!entry.isObject()) {
            continue;
        }
        std::unique_ptr<Contact> contact = ContactFactory::createFromJson(entry.toObject());
        if (contact) {
            loaded.push_back(std::move(contact));
        }
    }

    contacts_ = std::move(loaded);
    currentContactIndex_ = -1;
    clearDetailWidget();
    return true;
}

bool MainWindow::writeJsonFile(const QString &path)
{
    QJsonArray contactsArray;
    for (const std::unique_ptr<Contact> &contact : contacts_) {
        const QJsonDocument item = QJsonDocument::fromJson(contact->serialize().toUtf8());
        if (item.isObject()) {
            contactsArray.append(item.object());
        }
    }

    QJsonObject root;
    root["contacts"] = contactsArray;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::critical(this, "Write Error", QString("Cannot save file: %1").arg(path));
        return false;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    file.close();
    return true;
}
