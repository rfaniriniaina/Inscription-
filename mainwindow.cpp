#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // "database.csv" = "database.csv";

    // Correction des noms pour correspondre au fichier .ui
    ui->tableEditable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    loadFromCSV();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnAdd_clicked()
{
    QString name = ui->inputName->text();
    QString id = ui->inputID->text();
    QString date = ui->inputDate->date().toString("dd/MM/yyyy");

    if(name.isEmpty() || id.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir le nom et l'ID.");
        return;
    }

    int row = ui->tableEditable->rowCount();
    ui->tableEditable->insertRow(row);
    ui->tableEditable->setItem(row, 0, new QTableWidgetItem(name));
    ui->tableEditable->setItem(row, 1, new QTableWidgetItem(id));
    ui->tableEditable->setItem(row, 2, new QTableWidgetItem(date));

    saveToCSV();

    ui->inputName->clear();
    ui->inputID->clear();
}

void MainWindow::on_btnDelete_clicked()
{
    int row = ui->tableEditable->currentRow();
    if(row < 0) row = ui->tableEditable->currentRow();

    if(row >= 0) {
        ui->tableEditable->removeRow(row);
        saveToCSV();
    } else {
        QMessageBox::information(this, "Sélection", "Sélectionnez une ligne à supprimer.");
    }
}

void MainWindow::on_btnOK_clicked()
{
    // Recherche par nom (searchName dans le .ui)
    QString search = ui->searchName->text().toLower();
    for(int i = 0; i < ui->tableEditable->rowCount(); ++i) {
        bool match = ui->tableEditable->item(i, 0)->text().toLower().contains(search);
        ui->tableEditable->setRowHidden(i, !match);
    }
}

void MainWindow::on_btnCancel_clicked()
{
    ui->searchName->clear();
    ui->searchID->clear();
    for(int i = 0; i < ui->tableEditable->rowCount(); ++i) {
        ui->tableEditable->setRowHidden(i, false);
    }
}

void MainWindow::saveToCSV()
{
    QFile file("database.csv");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (int i = 0; i < ui->tableEditable->rowCount(); ++i) {
            // On vérifie que les items existent avant d'écrire
            if(ui->tableEditable->item(i, 0) && ui->tableEditable->item(i, 1) && ui->tableEditable->item(i, 2)) {
                out << ui->tableEditable->item(i, 0)->text() << ";"
                    << ui->tableEditable->item(i, 1)->text() << ";"
                    << ui->tableEditable->item(i, 2)->text() << "\n";
            }
        }
        file.close();
    }
}
void MainWindow::loadFromCSV()
{
    QFile file("database.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList fields = line.split(";");
        if (fields.size() == 3) {
            int row = ui->tableEditable->rowCount();

            ui->tableEditable->insertRow(row);
            ui->tableEditable->setItem(row, 0, new QTableWidgetItem(fields[0]));
            ui->tableEditable->setItem(row, 1, new QTableWidgetItem(fields[1]));
            ui->tableEditable->setItem(row, 2, new QTableWidgetItem(fields[2]));
        }
    }
    file.close();
}
