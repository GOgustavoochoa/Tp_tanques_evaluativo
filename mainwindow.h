#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QMessageBox>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    public slots:
    //tanque principal y provisoriamente el caudal paralelo
    void tank_principal_max();
    void dial_q_max_principal();
    void dial_q_paralelo();
    void lcd_q_principal(int value_dial);
    void lcd_q_paralelo(int value_dial);
    void tank1_barra();
    //tanque 1
    void tank1_capacidad();
    void dial_q_max_salida_tank1();
    void lcd_q_tank1(int value_dial);
    //tanque 2
    void tank2_capacidad();
    void dial_q_max_salida_tank2();
    void lcd_q_tank2(int value_dial);

    //progress bar tank1 y tank2
    void tanks_paralelo();
    void update_dials_tk_1_2();
    void update_caudales_in_out_paralelo();


private:
    Ui::MainWindow *ui;
    QTimer timer;
    double capacidad_0=0 ,caudal_0=0, tanq1_level=0, max_q_principal=0;
    double capacidad_1=0 , tanq_aux1_level=0, caudal_salida_1=0, max_q_tanq1=0, caudal_1=0;
    double capacidad_2=0 , tanq_aux2_level=0, caudal_salida_2=0, max_q_tanq2=0, caudal_2=0;
    double caudal_paralelo=0, max_paralelo=0, caudal_tank1_tank2_enable=0;
    double nivel_relativo=0;

};
#endif // MAINWINDOW_H
