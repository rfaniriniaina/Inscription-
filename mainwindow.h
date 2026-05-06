#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem>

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
    void on_btnAdd_clicked();
    void on_btnDelete_clicked();
    void on_btnOK_clicked();      // Recherche
    void on_btnCancel_clicked();  // Annuler recherche
    void loadFromCSV();
    void saveToCSV();

private:
    Ui::MainWindow *ui;
    const QString fileName = "database.csv";
};
#endif
