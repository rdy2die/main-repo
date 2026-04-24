#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QClipboard>
#include <QMessageBox>
#include <cstdlib>
#include <cstring>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    doOperation(Init, &context, NULL);
    ui->comboBoxFrom->setCurrentIndex(context.baseFrom - MIN_BASE);
    ui->comboBoxTo->setCurrentIndex(context.baseTo - MIN_BASE);

    connect(ui->convertButton, &QPushButton::clicked, this, &MainWindow::onConvertClicked);
    connect(ui->swapButton, &QPushButton::clicked, this, &MainWindow::onSwapClicked);
    connect(ui->copyButton, &QPushButton::clicked, this, &MainWindow::onCopyClicked);
    connect(ui->comboBoxFrom, &QComboBox::currentIndexChanged, this, &MainWindow::onBaseFromChanged);
    connect(ui->comboBoxTo, &QComboBox::currentIndexChanged, this, &MainWindow::onBaseToChanged);
}

MainWindow::~MainWindow()
{
    doOperation(Free, &context, NULL);
    delete ui;
}


void MainWindow::onConvertClicked()
{
    AppParams* params = (AppParams*)malloc(sizeof(AppParams));
    if (!params) return;

    params->newBaseFrom = ui->comboBoxFrom->currentText().toInt();
    params->newBaseTo = ui->comboBoxTo->currentText().toInt();

    QString text = ui->inputLineEdit->text();

    if (text.isEmpty()) {
        params->newInputValue = NULL;
    } else {
        std::string str = text.toStdString();
        params->newInputValue = strdup(str.c_str());
    }

    Error err = doOperation(Convert, &context, params);

    if (err != NoError) {
        showError(err);
        ui->Result->setText("");
    } else {
        ui->Result->setText(context.outputValue ? context.outputValue : "");
    }
    free(params);
}


void MainWindow::onBaseFromChanged()
{
    AppParams* params = (AppParams*)malloc(sizeof(AppParams));
    if (!params) return;

    params->newBaseFrom = ui->comboBoxFrom->currentText().toInt();
    params->newBaseTo = context.baseTo;
    params->newInputValue = context.inputValue;

    Error err = doOperation(Convert, &context, params);

    if (err != NoError) {
        ui->Result->setText("");
    } else if (context.outputValue) {
        ui->Result->setText(context.outputValue);
    }

    free(params);
}


void MainWindow::onBaseToChanged()
{
    AppParams* params = (AppParams*)malloc(sizeof(AppParams));
    if (!params) return;

    params->newBaseFrom = context.baseFrom;
    params->newBaseTo = ui->comboBoxTo->currentText().toInt();
    params->newInputValue = context.inputValue;

    Error err = doOperation(Convert, &context, params);

    if (err != NoError) {
        ui->Result->setText("");
    } else if (context.outputValue) {
        ui->Result->setText(context.outputValue);
    }

    free(params);
}


void MainWindow::onSwapClicked()
{
    AppParams* params = (AppParams*)malloc(sizeof(AppParams));
    if (!params) return;

    params->newBaseFrom = ui->comboBoxFrom->currentText().toInt();
    params->newBaseTo = ui->comboBoxTo->currentText().toInt();

    QString text = ui->inputLineEdit->text();

    if (text.isEmpty()) {
        params->newInputValue = NULL;
    } else {
        std::string str = text.toStdString();
        params->newInputValue = strdup(str.c_str());
    }

    Error err = doOperation(Swap, &context, params);

    if (err != NoError) {
        showError(err);
        free(params);
        return;
    }

    ui->comboBoxFrom->setCurrentIndex(context.baseFrom - MIN_BASE);
    ui->comboBoxTo->setCurrentIndex(context.baseTo - MIN_BASE);

    if (context.inputValue)
        ui->inputLineEdit->setText(context.inputValue);

    if (context.outputValue)
        ui->Result->setText(context.outputValue);

    free(params);
}


void MainWindow::onCopyClicked()
{
    doOperation(Copy, &context, NULL);
}



void MainWindow::showError(Error error)
{
    QMessageBox::critical(this, "Ошибка", getErrorMessage(error));
}

const char* MainWindow::getErrorMessage(Error error)
{
    switch (error) {
    case NoError: return "";
    case EmptyInput: return "Введите число";
    case InvalidBaseFrom: return "Некорректная исходная СС";
    case InvalidBaseTo: return "Некорректная целевая СС";
    case InvalidDigit: return "Недопустимый символ";
    case Overflow: return "Переполнение";
    case InvalidFormat: return "Некорректный формат";
    default: return "Ошибка";
    }
}
