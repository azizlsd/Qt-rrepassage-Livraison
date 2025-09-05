#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTextStream>
#include <QPrinter>
#include <QPageSize>
#include <QFileDialog>
#include <QFileInfo>
#include <QTextDocument>
#include <QPieSeries>
#include <QChart>
#include <QVBoxLayout>
#include <QPainter>
#include <QChartView>
#include <QSqlQuery>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include "twiliomanager.h"


QStringList marques = {
    "Ford", "Mercedes", "Renault", "Peugeot", "Citroën",
    "Volkswagen", "Nissan", "Toyota", "Hyundai", "Fiat"
};

QStringList fordModels = { "Transit", "Ranger", "Connect" };
QStringList mercedesModels = { "Sprinter", "Vito", "X-Class" };
QStringList renaultModels = { "Master", "Kangoo", "Trafic" };
QStringList peugeotModels = { "Boxer", "Partner", "Expert" };
QStringList citroenModels = { "Jumper", "Berlingo", "SpaceTourer" };
QStringList volkswagenModels = { "Transporter", "Crafter", "Caddy" };
QStringList nissanModels = { "NV200", "NV300", "NV400" };
QStringList toyotaModels = { "Proace", "Hilux", "Land Cruiser" };
QStringList hyundaiModels = { "H350", "iLoad", "i800" };
QStringList fiatModels = { "Ducato", "Fiorino", "Talento" };

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
//lors du l'excution
ui->stackedWidget->setCurrentIndex(1);

QIntValidator *intValidator = new QIntValidator(0, 100000000, this); // Only allows integers from 0 to 100000
ui->cin_livreur->setValidator(intValidator);
ui->telephone_livreur->setValidator(intValidator);


QRegularExpression charRegex("[a-zA-Z]*");
QRegularExpressionValidator* charValidator = new QRegularExpressionValidator(charRegex, this);
ui->nom_livreur->setValidator(charValidator);
ui->prenom_livreur->setValidator(charValidator);



ui->tableView_livreur->setModel(l.afficher());
ui->id_livreur->hide();


// Remplir le comboBox des marques
ui->marque_vehicule->addItems(marques);
remplir_ComboBox_livreur();

ui->tableView_vehicule->setModel(v.afficher());



QIntValidator *intValidatorAnne = new QIntValidator(1000, 10000, this);
ui->annee_vehicule->setValidator(intValidatorAnne);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_bt_ajouter_livreur_clicked()
{
//etape1:Recupération du cordonné d'apres ui
QString cin=ui->cin_livreur->text();
QString nom=ui->nom_livreur->text();
QString prenom=ui->prenom_livreur->text();
QString email=ui->email_livreur->text();
QString telephone=ui->telephone_livreur->text();
int salaire=ui->salaire_livreur->text().toInt();
QDate naissance=ui->naissance_livreur->date();
QString sexe=ui->sexe_livreur->currentText();
    //etape2:Controle de Saisie
// Create a QRegularExpression object for email validation
QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");//aa@aa.aa
// Check if the email is valid
if (!emailRegex.match(email).hasMatch()) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("L'adresse email est invalide"), QMessageBox::Cancel);
    return;
}

// Check if the telephone number has exactly 8 characters
if (telephone.length() != 8) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Le numéro de téléphone doit contenir 8 caractères"), QMessageBox::Cancel);
    return;
}
if(cin==""||nom==""||prenom==""||email==""||telephone==""||salaire==0)
{

    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;
}

    //etape3:appel du fonction ajout
livreurs l(cin,nom,prenom,telephone,email,salaire,sexe,naissance);
bool test=l.ajouter();
    //etape4:Message du resultat !  avec succes ou non
if(test)
{


    QMessageBox::information(nullptr, QObject::tr(""),
                          QObject::tr("Ajout avec succées"), QMessageBox::Cancel);

ui->tableView_livreur->setModel(l.afficher());
ui->id_livreur->clear();
ui->cin_livreur->clear();
ui->nom_livreur->clear();
ui->prenom_livreur->clear();
ui->telephone_livreur->clear();
ui->email_livreur->clear();
ui->salaire_livreur->clear();
ui->sexe_livreur->setCurrentIndex(0);
ui->naissance_livreur->clear();

remplir_ComboBox_livreur();
}
else
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Ajout échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_modifier_livreur_clicked()
{
//etape1:Recupération du cordonné d'apres ui
int id_livreur=ui->id_livreur->text().toInt();
QString cin=ui->cin_livreur->text();
QString nom=ui->nom_livreur->text();
QString prenom=ui->prenom_livreur->text();
QString email=ui->email_livreur->text();
QString telephone=ui->telephone_livreur->text();
int salaire=ui->salaire_livreur->text().toInt();
QDate naissance=ui->naissance_livreur->date();
QString sexe=ui->sexe_livreur->currentText();
    //etape2:Controle de Saisie
if(id_livreur==0)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                          QObject::tr("Tu dois choisir une ligne a supprimer d'apres le tableau "), QMessageBox::Cancel);
    return;
}
// Create a QRegularExpression object for email validation
QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");//aa@aa.aa
// Check if the email is valid
if (!emailRegex.match(email).hasMatch()) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("L'adresse email est invalide"), QMessageBox::Cancel);
    return;
}

// Check if the telephone number has exactly 8 characters
if (telephone.length() != 8) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Le numéro de téléphone doit contenir 8 caractères"), QMessageBox::Cancel);
    return;
}
if(cin==""||nom==""||prenom==""||email==""||telephone==""||salaire==0)
{

    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;
}

    //etape3:appel du fonction ajout
livreurs l(id_livreur,cin,nom,prenom,telephone,email,salaire,sexe,naissance);
bool test=l.modifier();
    //etape4:Message du resultat !  avec succes ou non
if(test)
{


    QMessageBox::information(nullptr, QObject::tr(""),
                          QObject::tr("Modification avec succées"), QMessageBox::Cancel);

ui->tableView_livreur->setModel(l.afficher());
ui->id_livreur->clear();
ui->cin_livreur->clear();
ui->nom_livreur->clear();
ui->prenom_livreur->clear();
ui->telephone_livreur->clear();
ui->email_livreur->clear();
ui->salaire_livreur->clear();
ui->sexe_livreur->setCurrentIndex(0);
ui->naissance_livreur->clear();

remplir_ComboBox_livreur();
    addToHistoryLivreur("Mise à jour du livreur", QString::number(id_livreur));

}
else
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Modification échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_supprimer_livreur_clicked()
{
    int id_livreur=ui->id_livreur->text().toInt();
    if(id_livreur==0)
    {
        QMessageBox::warning(nullptr, QObject::tr(""),
                              QObject::tr("Tu dois choisir une ligne a supprimer d'apres le tableau "), QMessageBox::Cancel);
        return;
    }
    else
    {
    bool test=l.supprimer(id_livreur);
    if(test)
       {
        QMessageBox::information(nullptr, QObject::tr(""),
                              QObject::tr("Suppression avec succées"), QMessageBox::Cancel);
        ui->tableView_livreur->setModel(l.afficher());
ui->id_livreur->clear();
ui->cin_livreur->clear();
ui->nom_livreur->clear();
ui->prenom_livreur->clear();
ui->telephone_livreur->clear();
ui->email_livreur->clear();
ui->salaire_livreur->clear();
ui->sexe_livreur->setCurrentIndex(0);
ui->naissance_livreur->clear();

remplir_ComboBox_livreur();

addToHistoryLivreur("Suppression du livreur", QString::number(id_livreur));

    }
    else
    {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("Suppression échoué"), QMessageBox::Cancel);
    }


    }
}

void MainWindow::on_tableView_livreur_clicked(const QModelIndex &index)
{

    //etape1: numero du ligne ! clicked !
    QAbstractItemModel* model = ui->tableView_livreur->model();

        int row = index.row();
    //etape2:  table du format matrice , recuperation du donne
        QString id_livreur = model->data(model->index(row, 0)).toString();
        QString cin = model->data(model->index(row, 1)).toString();
        QString nom = model->data(model->index(row, 2)).toString();
        QString prenom = model->data(model->index(row, 3)).toString();
        QString telephone = model->data(model->index(row, 4)).toString();
        QString email = model->data(model->index(row, 5)).toString();
        QString salaire = model->data(model->index(row, 6)).toString();
        QString sexe = model->data(model->index(row, 7)).toString();
        QDate naissance = model->data(model->index(row, 8)).toDate();

        //etape3: insertion dans ui  ( lineEdit , comboBox)

        ui->id_livreur->setText(id_livreur);
        ui->cin_livreur->setText(cin);
        ui->nom_livreur->setText(nom);
        ui->prenom_livreur->setText(prenom);
        ui->telephone_livreur->setText(telephone);
        ui->email_livreur->setText(email);
        ui->salaire_livreur->setText(salaire);
        ui->sexe_livreur->setCurrentText(sexe);
        ui->naissance_livreur->setDate(naissance);

}


void MainWindow::on_bt_chercher_livreur_clicked()
{
QString choix=ui->choix_livreur->currentText();
QString text=ui->chercher_livreur->text();

ui->tableView_livreur->setModel(l.chercher(choix,text));
}

void MainWindow::on_bt_tri_livreur_clicked()
{
QString choix=ui->choix_livreur->currentText();
QString asc_livreur=ui->asc_livreur->currentText();
if(asc_livreur=="ASCENDANT")
{
    ui->tableView_livreur->setModel(l.tri(choix,"ASC"));
}
else
{
    ui->tableView_livreur->setModel(l.tri(choix,"DESC"));

}

}

void MainWindow::on_bt_pdf_livreur_clicked()
{
    QString strStream;
    QTextStream out(&strStream);

    const int rowCount = ui->tableView_livreur->model()->rowCount();
    const int columnCount = ui->tableView_livreur->model()->columnCount();

    out << "<html>\n"
           "<head>\n"
           "<meta Content=\"Text/html; charset=Windows-1251\">\n"
           "<title>%1</title>\n"
           "<style>\n"
           "table {\n"
           "    width: 100%;\n"
           "    border-collapse: collapse;\n"
           "}\n"
           "th, td {\n"
           "    padding: 8px;\n"
           "    text-align: left;\n"
           "    border-bottom: 1px solid #ddd;\n"
           "}\n"
           "tr:nth-child(even) {\n"
           "    background-color: #f2f2f2;\n"
           "}\n"
           "</style>\n"
           "</head>\n"
           "<body bgcolor=#ffffff link=#5000A0>\n"
           "<center> <H1>Liste des Livreurs</H1></center><br/><br/>\n"
           "<img src=\"path/to/your/image.jpg\" alt=\"Description of image\" style=\"max-width: 100%; height: auto;\">\n"
           "<table>\n";

    // headers
    out << "<thead><tr bgcolor=#f0f0f0> <th>Numero</th>";
    for (int column = 0; column < columnCount; column++)
    {
        if (!ui->tableView_livreur->isColumnHidden(column))
        {
            out << QString("<th>%1</th>").arg(ui->tableView_livreur->model()->headerData(column, Qt::Horizontal).toString());
        }
    }
    out << "</tr></thead>\n";

    // data table
    for (int row = 0; row < rowCount; row++)
    {
        out << "<tr> <td>" << row + 1 << "</td>";
        for (int column = 0; column < columnCount; column++)
        {
            if (!ui->tableView_livreur->isColumnHidden(column))
            {
                QString data = ui->tableView_livreur->model()->data(ui->tableView_livreur->model()->index(row, column)).toString().simplified();
                out << QString("<td>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
            }
        }
        out << "</tr>\n";
    }



    QString fileName = QFileDialog::getSaveFileName((QWidget *)0, "Sauvegarder en PDF", QString(), "*.pdf");
    if (QFileInfo(fileName).suffix().isEmpty())
    {
        fileName.append(".pdf");
    }

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPageSize::A4);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(strStream);
    doc.print(&printer);

}



void MainWindow::on_bt_stat_livreur_clicked()
{
    QMap<QString, int> stats = l.statistiquesParSexe();

        QPieSeries *series = new QPieSeries();
        for (auto it = stats.begin(); it != stats.end(); ++it) {
            series->append(it.key(), it.value());
        }

        QChart *chart = new QChart();
        chart->addSeries(series);
        chart->setTitle("Statistiques des Livreurs par sexe");

        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);

        QDialog *chartDialog = new QDialog(this);
        chartDialog->setWindowTitle("Graphique des Statistiques");
        chartDialog->setFixedSize(480, 240);
        QVBoxLayout *layout = new QVBoxLayout();
        layout->addWidget(chartView);
        chartDialog->setLayout(layout);

        chartDialog->exec();
}

void MainWindow::on_marque_vehicule_currentTextChanged(const QString &marque)
{
    ui->modele_vehicule->clear(); // Effacer les modèles précédents

    if (marque == "Ford") {
        ui->modele_vehicule->addItems(fordModels);
    } else if (marque == "Mercedes") {
        ui->modele_vehicule->addItems(mercedesModels);
    } else if (marque == "Renault") {
        ui->modele_vehicule->addItems(renaultModels);
    } else if (marque == "Peugeot") {
        ui->modele_vehicule->addItems(peugeotModels);
    } else if (marque == "Citroën") {
        ui->modele_vehicule->addItems(citroenModels);
    } else if (marque == "Volkswagen") {
        ui->modele_vehicule->addItems(volkswagenModels);
    } else if (marque == "Nissan") {
        ui->modele_vehicule->addItems(nissanModels);
    } else if (marque == "Toyota") {
        ui->modele_vehicule->addItems(toyotaModels);
    } else if (marque == "Hyundai") {
        ui->modele_vehicule->addItems(hyundaiModels);
    } else if (marque == "Fiat") {
        ui->modele_vehicule->addItems(fiatModels);
    }
}


void MainWindow::remplir_ComboBox_livreur()
{

    ui->livreur_vehicule->clear();

    QSqlQuery query;

    query.prepare("SELECT prenom || ' ' || nom AS FullName FROM LIVREURS");
    if (query.exec())
    {
        while (query.next())
        {
            QString FullName = query.value(0).toString();
            ui->livreur_vehicule->addItem(FullName);
        }
    }

}

void MainWindow::on_bt_ajouter_vehicule_clicked()
{
QString marque=ui->marque_vehicule->currentText();
QString modele=ui->modele_vehicule->currentText();
int annee=ui->annee_vehicule->text().toInt();
QString livreur_FullName=ui->livreur_vehicule->currentText();
QString matricule=ui->matricule_vehicule->text();
if(annee<2000)
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("l'annee doit etre superier ou égale à 2000 "), QMessageBox::Cancel);
    return;
}
QRegularExpression MatriculeRegex(R"(^\d{3}TUN\d{1,4}$)");

if (!MatriculeRegex.match(matricule).hasMatch()) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("La matricule doit etre du cetter format ###TUN####"), QMessageBox::Cancel);
    return;
}
int id_livreur =l.chercherIdLivreurDapreFullName(livreur_FullName);

vehicule v(marque,modele,annee,matricule,id_livreur);
bool test =v.ajouter();

if(test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                          QObject::tr("Ajout avec succées"), QMessageBox::Cancel);
    ui->tableView_vehicule->setModel(v.afficher());
ui->matricule_vehicule->clear();
ui->annee_vehicule->clear();


TwilioManager sms;
QString message = "Bonjour Mr/Mme " + livreur_FullName + ",\n\n"
                  "Vous êtes assigné à la voiture suivante :\n"
                  "Modèle : " + modele + "\n"
                  "Marque : " + marque + "\n"
                  "Matricule : " + matricule + "\n\n"
                  "Merci et bonne route !";
sms.sendSMS(message);


}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                          QObject::tr("Ajout échoué"), QMessageBox::Cancel);
}

}

void MainWindow::on_bt_supprimer_vehicule_clicked()
{
    int id_vehicule=ui->id_vehicule->text().toInt();
    if(id_vehicule==0)
    {
        QMessageBox::warning(nullptr, QObject::tr(""),
                              QObject::tr("Tu dois choisir une ligne a supprimer d'apres le tableau "), QMessageBox::Cancel);
        return;
    }
    else
    {
    bool test=v.supprimer(id_vehicule);
    if(test)
       {
        QMessageBox::information(nullptr, QObject::tr(""),
                              QObject::tr("Suppression avec succées"), QMessageBox::Cancel);
        ui->tableView_vehicule->setModel(v.afficher());
        addToHistory("Suppression du vehicule", QString::number(id_vehicule));

    }
    else
    {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("Suppression échoué"), QMessageBox::Cancel);
    }


    }
}

void MainWindow::on_bt_modifier_vehicule_clicked()
{
    {
    QString marque=ui->marque_vehicule->currentText();
    QString modele=ui->modele_vehicule->currentText();
    int annee=ui->annee_vehicule->text().toInt();
    QString livreur_FullName=ui->livreur_vehicule->currentText();
    QString matricule=ui->matricule_vehicule->text();
    if(annee<2000 && annee<QDate::currentDate().year()+1)
    {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("l'annee doit etre superier ou égale à 2000 "), QMessageBox::Cancel);
        return;
    }
    QRegularExpression MatriculeRegex(R"(^\d{3}TUN\d{1,4}$)");

    if (!MatriculeRegex.match(matricule).hasMatch()) {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("La matricule doit etre du cetter format ###TUN####"), QMessageBox::Cancel);
        return;
    }
    int id_vehicule =ui->id_vehicule->text().toInt();

    int id_livreur =l.chercherIdLivreurDapreFullName(livreur_FullName);
    vehicule v(id_vehicule,marque,modele,annee,matricule,id_livreur);
    bool test =v.modifier();

    if(test)
    {
        QMessageBox::information(nullptr, QObject::tr(""),
                              QObject::tr("Mise à jour avec succées"), QMessageBox::Cancel);
        ui->tableView_vehicule->setModel(v.afficher());
    ui->matricule_vehicule->clear();
    ui->annee_vehicule->clear();

    addToHistory("Mise à jour du vehicule", QString::number(id_vehicule));

    }
    else
    {
        QMessageBox::warning(nullptr, QObject::tr(""),
                              QObject::tr("Mise à jour échoué"), QMessageBox::Cancel);
    }

    }

}




void MainWindow::on_bt_from_livreur_to_vehicule_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

}

void MainWindow::on_bt_from_vehicule_to_livreur_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void MainWindow::addToHistory(const QString &action, const QString &id)
{
    // Chemin du fichier historique
    QString filePath = "/Users/Msi/OneDrive/Documents/projet_moemen/historique_vehicule.txt";
    QFile file(filePath);

    // Ouvrir le fichier en mode ajout
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        return;
    }

    // Créer un flux texte pour écrire dans le fichier
    QTextStream out(&file);

    // Obtenir la date et l'heure actuelles
    QDateTime currentDateTime = QDateTime::currentDateTime();

    // Écrire l'action dans le fichier historique avec la date et l'heure
    out << currentDateTime.toString("yyyy-MM-dd hh:mm:ss") << " - " << action;
    if (!id.isEmpty()) {
        out << " : " << id;
    }
    out << "\n";

    // Fermer le fichier
    file.close();
}


void MainWindow::on_bt_historique_vehicule_clicked()
{
    QString filePath = "/Users/Msi/OneDrive/Documents/projet_moemen/historique_vehicule.txt";
    QFile file(filePath);
    // Vérifier si le fichier peut être ouvert en mode lecture
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier d'historique.");
        return;
    }

    // Lire tout le contenu du fichier historique
    QTextStream in(&file);
    QString historyContent = in.readAll();

    // Afficher le contenu dans une boîte de dialogue ou une zone de texte
    QMessageBox::information(this, "Historique des actions", historyContent);

    // Fermer le fichier
    file.close();
}

void MainWindow::on_tableView_vehicule_clicked(const QModelIndex &index)
{

    //etape1: numero du ligne ! clicked !
    QAbstractItemModel* model = ui->tableView_vehicule->model();

        int row = index.row();
    //etape2:  table du format matrice , recuperation du donne
        QString id_vehicule = model->data(model->index(row, 0)).toString();
        QString marque = model->data(model->index(row, 1)).toString();
        QString modele = model->data(model->index(row, 2)).toString();
        QString annee = model->data(model->index(row, 3)).toString();
        QString matricule = model->data(model->index(row, 4)).toString();
        int id_livreur = model->data(model->index(row, 5)).toString().toInt();


        //etape3: insertion dans ui  ( lineEdit , comboBox)

        ui->id_vehicule->setText(id_vehicule);
        ui->marque_vehicule->setCurrentText(marque);
        ui->modele_vehicule->setCurrentText(modele);
        ui->annee_vehicule->setText(annee);
        ui->matricule_vehicule->setText(matricule);
        QString livreur_FullName =l.chercherFullNameDapreIdLivreur(id_livreur);
        ui->livreur_vehicule->setCurrentText(livreur_FullName);
}

void MainWindow::on_bt_historique_clicked()
{
    QString filePath = "/Users/Msi/OneDrive/Documents/projet_moemen/historique_livreur.txt";
    QFile file(filePath);
    // Vérifier si le fichier peut être ouvert en mode lecture
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier d'historique.");
        return;
    }

    // Lire tout le contenu du fichier historique
    QTextStream in(&file);
    QString historyContent = in.readAll();

    // Afficher le contenu dans une boîte de dialogue ou une zone de texte
    QMessageBox::information(this, "Historique des actions", historyContent);

    // Fermer le fichier
    file.close();
}
void MainWindow::addToHistoryLivreur(const QString &action, const QString &id)
{
    // Chemin du fichier historique
    QString filePath = "/Users/Msi/OneDrive/Documents/projet_moemen/historique_livreur.txt";
    QFile file(filePath);

    // Ouvrir le fichier en mode ajout
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        return;
    }

    // Créer un flux texte pour écrire dans le fichier
    QTextStream out(&file);

    // Obtenir la date et l'heure actuelles
    QDateTime currentDateTime = QDateTime::currentDateTime();

    // Écrire l'action dans le fichier historique avec la date et l'heure
    out << currentDateTime.toString("yyyy-MM-dd hh:mm:ss") << " - " << action;
    if (!id.isEmpty()) {
        out << " : " << id;
    }
    out << "\n";

    // Fermer le fichier
    file.close();
}
