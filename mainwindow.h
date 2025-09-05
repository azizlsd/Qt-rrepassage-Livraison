#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "livreurs.h"
#include "vehicules.h"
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

    void on_bt_ajouter_livreur_clicked();

    void on_bt_modifier_livreur_clicked();

    void on_bt_supprimer_livreur_clicked();

    void on_tableView_livreur_clicked(const QModelIndex &index);

    void on_bt_chercher_livreur_clicked();

    void on_bt_tri_livreur_clicked();

    void on_bt_pdf_livreur_clicked();

    void on_bt_stat_livreur_clicked();

    void on_marque_vehicule_currentTextChanged(const QString &arg1);

    void remplir_ComboBox_livreur();

    void on_bt_ajouter_vehicule_clicked();

    void on_bt_supprimer_vehicule_clicked();

    void on_bt_modifier_vehicule_clicked();

    void on_bt_from_livreur_to_vehicule_clicked();

    void on_bt_from_vehicule_to_livreur_clicked();

    void on_bt_historique_vehicule_clicked();

    void addToHistory(const QString &action, const QString &serviceName);

    void on_tableView_vehicule_clicked(const QModelIndex &index);

    void on_bt_historique_clicked();

    void addToHistoryLivreur(const QString &action, const QString &id);

private:
    Ui::MainWindow *ui;
    livreurs l;
    vehicule v;
};
#endif // MAINWINDOW_H
