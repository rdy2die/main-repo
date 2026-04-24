#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "appcontext.h"
#include "entrypoint.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConvertClicked();
    void onSwapClicked();
    void onCopyClicked();

    void onBaseFromChanged();
    void onBaseToChanged();
    const char* getErrorMessage(Error error);


private:
    Ui::MainWindow *ui;
    AppContext context;

    void showError(Error error);
};

#endif // MAINWINDOW_H
