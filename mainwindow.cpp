#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer.start(1000);

    //tanque principal
    //conecciones entre text_edits y los topes de dial
    connect(ui->capacidad_tank_principal, SIGNAL(editingFinished()), this, SLOT(tank_principal_max()));
    connect(ui->text_q_tank_principa, SIGNAL(editingFinished()), this, SLOT(dial_q_max_principal()));
    connect(ui->text_q_paralelo, SIGNAL(editingFinished()), this, SLOT(dial_q_paralelo()));
    //conecciones de diales con su lcd
    connect(ui->dial_q_tank_principal, SIGNAL(sliderMoved(int)), this, SLOT(lcd_q_principal(int)));
    connect(ui->dial_caudal_paralelo, SIGNAL(sliderMoved(int)), this, SLOT(lcd_q_paralelo(int)));

    //coneccion de la progress bar del tanque uno con el timer para actualizaciones constantes
    connect(&timer, SIGNAL(timeout()), this, SLOT(tank1_barra()));

    //tanque 1:
    //respectivas conecciones entre sus lineedits y su capacidad
    connect(ui->text_capacidad_tank1, SIGNAL(editingFinished()), this, SLOT(tank1_capacidad()));
    connect(ui->text_qmax_tank1, SIGNAL(editingFinished()), this, SLOT(dial_q_max_salida_tank1()));
    connect(ui->dial_tank1, SIGNAL(sliderMoved(int)), this, SLOT(lcd_q_tank1(int)));

    //tanque 2:
    connect(ui->text_capacidad_tank2, SIGNAL(editingFinished()), this, SLOT(tank2_capacidad()));
    connect(ui->text_qmax_tank2, SIGNAL(editingFinished()), this, SLOT(dial_q_max_salida_tank2()));
    connect(ui->dial_tank2, SIGNAL(sliderMoved(int)), this, SLOT(lcd_q_tank2(int)));

    //Coneccion de ambos tanques auxiliares (tank1 y tank2) por medio de un timer
    connect(&timer, SIGNAL(timeout()), this, SLOT(tanks_paralelo()));
    //funcion actualizacion de salidas de tanques auxiliares
    connect(&timer, SIGNAL(timeout()), this, SLOT(update_dials_tk_1_2()));
    //funcion encargada de llevar la actualizacion entre el tanque principal y los auxiliares, por medio del dial paralelo
    connect(&timer, SIGNAL(timeout()), this, SLOT(update_caudales_in_out_paralelo()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::tank_principal_max(){
        QString texto = ui->capacidad_tank_principal->text();
        bool ok;
        int valor = texto.toInt(&ok);

        if (ok) {
            if(valor>0){

                if(capacidad_0 > 0){
                    nivel_relativo = tanq1_level / capacidad_0;
                }

                capacidad_0 = valor;
                ui->tank_principal->setMaximum(valor);

                tanq1_level = nivel_relativo * capacidad_0;

                ui->tank_principal->setValue(tanq1_level);

                //habilito tanto el caudal del tanque principal como del caudal max de salida
                ui->text_q_tank_principa->setEnabled(true);
                ui->text_q_paralelo->setEnabled(true);

            }else{
                ui->text_alertas->setText("Capacidad incorrecta (<0)");
            }
        } else {
            ui->text_alertas->setText("Capacidad incorrecta");
        }
}

void MainWindow::dial_q_max_principal(){
    //se habilito el lineedit del texto de la q principal
    QString texto = ui->text_q_tank_principa->text();
    bool ok;
    int valor = texto.toInt(&ok);

    if (ok) {
        if(valor>0){
        max_q_principal = valor;
        ui->dial_q_tank_principal->setMaximum(valor);
        ui->dial_q_tank_principal->setEnabled(true);
        }else{
            ui->text_alertas->setText("Caudal maximo incorrecto (<0)");
        }
    } else {
        ui->text_alertas->setText("Caudal maximo incorrecto");
    }
}

void MainWindow::dial_q_paralelo(){
    QString texto = ui->text_q_paralelo->text();
    bool ok;
    int valor = texto.toInt(&ok);

    if(ok){
        if(valor>0){
        max_paralelo = valor;
        ui->dial_caudal_paralelo->setMaximum(valor);

        ui->dial_caudal_paralelo->setEnabled(true);
        }else{
            ui->text_alertas->setText("Caudal  maximo paralelo incorrecto (<0)");
        }
    }else{
        ui->text_alertas->setText("Caudal maximo paralelo incorrecto");
    }
}

void MainWindow::lcd_q_principal(int value_dial){
    //guardo en una variable value_dial y muestro en lcd el mismo
    caudal_0 = value_dial;
    ui->lcd_dial_tank_princiapl->display(value_dial);
}

void MainWindow::lcd_q_paralelo(int value_dial){
    //guardo en una variable value_dial y muestro en lcd el mismo
    caudal_paralelo = value_dial;
    ui->lcd_dial_paralelo->display(value_dial);
}

void MainWindow::tank1_barra(){
    //tengo todos los datos solo queda verificar que el tanque tenga mas de 10% y en todo caso cerrar q_paralelo hasta que suba

    qDebug() << "---------------";
    qDebug() << "q0: " << caudal_0;
    qDebug() << "q_par: " << caudal_paralelo;
    qDebug() << "nivel tank0: "<< tanq1_level;

    if(capacidad_0 == 0 || max_paralelo==0 || max_q_principal==0){
        if(max_paralelo == 0 && max_q_principal == 0){
            ui->text_alertas->setText("Determinar caudal maximo de salida y entrada");
        }else if(max_q_principal == 0 && max_paralelo != 0){
            ui->text_alertas->setText("Determinar caudal principal");
        }else if(max_q_principal != 0 && max_paralelo == 0){
            ui->text_alertas->setText("Determinar caudal maximo salida");
        }
        return;
        // para evitar problemas cuando capacidad sea cero al comienzo del programa
    }

    if(tanq1_level>0.1*capacidad_0 && tanq1_level < capacidad_0){

        //por si entro despues de venir de bloquear el dial paralelo
        ui->dial_q_tank_principal->setEnabled(true);

        //habilita el caudal paralelo SOLO si hay al menos un tanque auxiliar activo
        if (ui->habilitacion_tank1->isChecked() || ui->habilitacion_tank2->isChecked()) {
            ui->dial_caudal_paralelo->setEnabled(true);
        }else {
            ui->dial_caudal_paralelo->setEnabled(false);
            ui->dial_caudal_paralelo->setValue(0);
            caudal_paralelo=0;
        }

        ui->text_alertas->setText("Estado normal...");
        tanq1_level = tanq1_level + (caudal_0/3600.0 - caudal_paralelo/3600.0);
        ui->tank_principal->setValue(tanq1_level);

    }else if(tanq1_level >= capacidad_0 && capacidad_0 != 0){
        ui->text_alertas->setText("TANQUE LLENO...");

        tanq1_level = capacidad_0;
        ui->dial_q_tank_principal->setValue(0);
        ui->dial_q_tank_principal->setEnabled(false);
        caudal_0 = 0;
        ui->lcd_dial_tank_princiapl->display(0);

        tanq1_level = tanq1_level - (caudal_paralelo/3600.0);

    }else if(tanq1_level < 0.1*capacidad_0){

        if(tanq1_level<0){
            tanq1_level=0;
        }//por si el tanque supera su capacidad, para evitar errores de tanque>capacidad

        ui->text_alertas->setText("Nivel =< 10%");

        ui->dial_caudal_paralelo->setValue(0);
        ui->dial_caudal_paralelo->setEnabled(false);

        tanq1_level = tanq1_level + (caudal_0/3600.0);
    }
}

//tanque 1:

void MainWindow::tank1_capacidad(){
    QString texto = ui->text_capacidad_tank1->text();
    bool ok;
    int valor = texto.toInt(&ok);

    if(ok){
        if(valor>0){
            if(capacidad_1>0){
                nivel_relativo = tanq_aux1_level / capacidad_1;
            }

            ui->tank_1->setMaximum(valor);
            capacidad_1 = valor;

            tanq_aux1_level = capacidad_1 * nivel_relativo;

            ui->tank_1->setValue(tanq_aux1_level);

            //habilito lineedit del caudal maximo de salida para el dial
            ui->text_qmax_tank1->setEnabled(true);
        }else{
            ui->text_alertas_2->setText("Capacidad incorrecta tanque_aux_1(<0)");
        }
    }else{
        ui->text_alertas_2->setText("Capacidad incorrecta...");
    }
}

void MainWindow::dial_q_max_salida_tank1(){
    QString texto = ui->text_qmax_tank1->text();
    bool ok;
    int valor = texto.toInt(&ok);

    if(ok){
        if(valor>0){
        ui->dial_tank1->setMaximum(valor);
        ui->habilitacion_tank1->setEnabled(true);
        }else{
            ui->text_alertas_2->setText("Caudal maximo ingresado incorrecto tanque_aux_1 (<0)");
        }
    }else{
        ui->text_alertas_2->setText("Caudal maximo ingresado incorrecto");
    }
}

void MainWindow::lcd_q_tank1(int value_dial){
    //me falta conectar el lcd con el dial del tanque 1
    caudal_salida_1 = value_dial;
    ui->lcd_tank1->display(caudal_salida_1);
}

//tanque 2:

void MainWindow::tank2_capacidad(){
    QString texto = ui->text_capacidad_tank2->text();
    bool ok;
    int valor = texto.toInt(&ok);

    if(ok){
        if(valor>0){
            if(capacidad_2>0){
                nivel_relativo = tanq_aux2_level / capacidad_2;
            }
            ui->tank_2->setMaximum(valor);
            capacidad_2 = valor;

            tanq_aux2_level = capacidad_2 * nivel_relativo;

            ui->tank_2->setValue(tanq_aux2_level);

            //habilito tanto el caudal del tanque principal como del caudal max de salida
            ui->text_qmax_tank2->setEnabled(true);
        }else{
            ui->text_alertas_2->setText("Capacidad incorrecta tanque_aux_2 (<0)");
        }
    }else{
        ui->text_alertas_2->setText("Capacidad incorrecta...");
    }
}

void MainWindow::dial_q_max_salida_tank2(){
    QString texto = ui->text_qmax_tank2->text();
    bool ok;
    int valor = texto.toInt(&ok);

    if(ok){
        if(valor>0){
            ui->dial_tank2->setMaximum(valor);
            //ACA YA SE PUEDE HABILITAR EL ENABLE DE ESTE TANQUE
            ui->habilitacion_tank2->setEnabled(true);
        }else{
            ui->text_alertas_2->setText("Caudal maximo tanque_aux_2 incorrecto (<0)");
        }
    }else{
        ui->text_alertas_2->setText("Caudal maximo incorrecto...");
    }
}

void MainWindow::lcd_q_tank2(int value_dial){
    //me falta conectar el lcd con el dial del tanque 1
    caudal_salida_2 = value_dial;
    ui->lcd_tank2->display(caudal_salida_2);
}

//funciones principales de control de auxiliares:

void MainWindow::update_dials_tk_1_2(){
    // Luego de setValue(...) de tank_1 y tank_2:
    if (capacidad_1 != 0 && tanq_aux1_level > 0.1*capacidad_1) {
        ui->dial_tank1->setEnabled(true);
    } else {
        ui->dial_tank1->setEnabled(false);
        ui->dial_tank1->setValue(0);
        caudal_salida_1 = 0;
    }

    if (capacidad_2 != 0 && tanq_aux2_level > 0.1*capacidad_2) {
        ui->dial_tank2->setEnabled(true);
    } else {
        ui->dial_tank2->setEnabled(false);
        ui->dial_tank2->setValue(0);
        caudal_salida_2 = 0;
    }

    //falta refrescar los lcd para continuidad del programa
    ui->lcd_tank1->display(caudal_salida_1);
    ui->lcd_tank2->display(caudal_salida_2);
}

void MainWindow::update_caudales_in_out_paralelo(){

    //  Si el tanque principal no tiene al menos su 10% ni siquiera actualiza el paralelo
    if (tanq1_level <= 0.1 * capacidad_0) {
        ui->dial_caudal_paralelo->setEnabled(false);
        ui->dial_caudal_paralelo->setValue(0);
        caudal_paralelo = 0;
        ui->lcd_dial_paralelo->display(0);
        return; // Evita que siga habilitando los caudales de salida
    }


    // Tanque 1:
    if (ui->habilitacion_tank1->isChecked()) {
        if (tanq_aux1_level > 0.1 * capacidad_1 && tanq_aux1_level < capacidad_1) {
            ui->dial_tank1->setEnabled(true);
            ui->dial_caudal_paralelo->setEnabled(true);
        }
        else if (tanq_aux1_level >= capacidad_1 && capacidad_1 != 0) {
            tanq_aux1_level = capacidad_1;
            ui->habilitacion_tank1->setChecked(false); // se llena, se desactiva
        }
        else if (tanq_aux1_level <= 0.1 * capacidad_1) {
            if(tanq_aux1_level<0){
                tanq_aux1_level=0;
            }
            ui->dial_tank1->setValue(0);
            ui->dial_tank1->setEnabled(false);
            ui->lcd_tank1->display(0);
        }
    }

    if (ui->habilitacion_tank2->isChecked()) {

        if (tanq_aux2_level > 0.1 * capacidad_2 && tanq_aux2_level < capacidad_2) {
            ui->dial_tank2->setEnabled(true);
            ui->dial_caudal_paralelo->setEnabled(true);
        }
        else if (tanq_aux2_level >= capacidad_2 && capacidad_2 != 0) {
            tanq_aux2_level = capacidad_2;
            ui->habilitacion_tank2->setChecked(false); // se llena, se desactiva
        }
        else if (tanq_aux2_level <= 0.1 * capacidad_2) {
            if(tanq_aux2_level<0){
                tanq_aux2_level=0;
            }
            ui->dial_tank2->setValue(0);
            ui->dial_tank2->setEnabled(false);
            ui->lcd_tank2->display(0);
        }
    }

    //Control global del caudal paralelo, IMPORTANTE JUNTO CON LA PRIMERA PARTE DE ESTE SLOT
    bool algun_tanque_activo = ui->habilitacion_tank1->isChecked() || ui->habilitacion_tank2->isChecked();
    bool todos_llenos = (tanq_aux1_level >= capacidad_1 && tanq_aux2_level >= capacidad_2);

    if (!algun_tanque_activo || todos_llenos) {
        ui->dial_caudal_paralelo->setEnabled(false);
        ui->dial_caudal_paralelo->setValue(0);
        caudal_paralelo = 0;
        ui->lcd_dial_paralelo->display(0);
    } else {
        ui->dial_caudal_paralelo->setEnabled(true);
    }

}

void MainWindow::tanks_paralelo(){

    if(ui->habilitacion_tank1->isChecked() && ui->habilitacion_tank2->isChecked() == false){
        caudal_1 = caudal_paralelo;

        if(tanq_aux1_level>0.1*capacidad_1 && tanq_aux1_level<capacidad_1){
            tanq_aux1_level= tanq_aux1_level + (caudal_1/3600.0 - caudal_salida_1/3600.0);
            ui->tank_1->setValue(tanq_aux1_level);

        }else if(tanq_aux1_level >= capacidad_1 && capacidad_1 != 0){
            tanq_aux1_level = tanq_aux1_level - (caudal_salida_1/3600.0);
            ui->tank_1->setValue(tanq_aux1_level);

        }else{
            tanq_aux1_level = tanq_aux1_level + (caudal_1/3600.0);
            ui->tank_1->setValue(tanq_aux1_level);
        }

    }else if(ui->habilitacion_tank2->isChecked() && ui->habilitacion_tank1->isChecked()==false){
        caudal_2 = caudal_paralelo;
        if(tanq_aux2_level>0.1*capacidad_2 && tanq_aux2_level<capacidad_1){
            tanq_aux2_level= tanq_aux2_level + (caudal_2/3600.0 - caudal_salida_2/3600.0);
            ui->tank_2->setValue(tanq_aux2_level);

        }else if(tanq_aux2_level >= capacidad_2 && capacidad_2 != 0){
            tanq_aux2_level = tanq_aux2_level - (caudal_salida_2/3600.0);
            ui->tank_2->setValue(tanq_aux2_level);

        }else{
            tanq_aux2_level = tanq_aux2_level + (caudal_2/3600.0);
            ui->tank_2->setValue(tanq_aux2_level);
        }

    }else if(ui->habilitacion_tank2->isChecked() && ui->habilitacion_tank1->isChecked()){

        caudal_2 = caudal_paralelo/2;
        caudal_1 = caudal_paralelo/2;

        //tanque 1:
        if(tanq_aux1_level>0.1*capacidad_1 && tanq_aux1_level<capacidad_1){
            tanq_aux1_level= tanq_aux1_level + (caudal_1/3600.0 - caudal_salida_1/3600.0);
            ui->tank_1->setValue(tanq_aux1_level);

        }else if(tanq_aux1_level >= capacidad_1 && capacidad_1 != 0){
            tanq_aux1_level = tanq_aux1_level - (caudal_salida_1/3600.0);
            ui->tank_1->setValue(tanq_aux1_level);

        }else{
            tanq_aux1_level = tanq_aux1_level + (caudal_1/3600.0);
            ui->tank_1->setValue(tanq_aux1_level);
        }

        //tanque 2:
        if(tanq_aux2_level>0.1*capacidad_2 && tanq_aux2_level<capacidad_1){
            tanq_aux2_level= tanq_aux2_level + (caudal_2/3600.0 - caudal_salida_2/3600.0);
            ui->tank_2->setValue(tanq_aux2_level);

        }else if(tanq_aux2_level >= capacidad_2 && capacidad_2 != 0){
            tanq_aux2_level = tanq_aux2_level - (caudal_salida_2/3600.0);
            ui->tank_2->setValue(tanq_aux2_level);

        }else{
            tanq_aux2_level = tanq_aux2_level + (caudal_2/3600.0);
            ui->tank_2->setValue(tanq_aux2_level);
        }
    }
    qDebug()<< "--------";
    qDebug()<< tanq_aux1_level;
    qDebug()<< tanq_aux2_level;
}
