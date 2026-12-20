#pragma once
#include "physics.h"

struct SimulationConfig {
    // параметры particle и magnetic
    float charge = 3; //элементарные единицы
    float mass = 1.0073f; //а.е.м.
    float st_x = 0.0f; //м
    float st_y = 0.0f;
    float st_z = 0.0f;
    float st_vx = 50000.0f; // м/с
    float st_vy = 0.0f;
    float st_vz = 50000.0f;
    
    float magnetic_x = 0.5f; //мТл
    float magnetic_y = 0.0f; 
    float magnetic_z = 0.0f; 
    float magnetic_gradient = 0.5f; // мТл/м
    MagneticFieldType magnetic_field_type = MagneticFieldType::Const;

    // cостояние симуляции
    bool isRunning = 0;
    bool isProjXY = 0;
    bool isProjXZ = 0;
    bool isProjYZ = 0;
    int animSpeed = 1;
    // bool showFieldLines = 0;
    
    //масштаб
    // float time_scale = 30.0f;
    float space_scale = 0.05;
    
    //метод для сброса параметров
    void resetToDefaults() {
        charge = 3; 
        mass = 1.0073f; 
        magnetic_x = 0.5f; 
        magnetic_y = 0.0f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.5f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 50000.0f; 
        st_vy = 0.0f;
        st_vz = 50000.0f;
    }

    void setProjXZ(){
    isProjXZ = 1;
    isProjXY = 0;
    isProjYZ = 0;
    }
    void setProjXY(){
    isProjYZ = 0;
    isProjXY = 1;
    isProjXZ = 0;
    }
    void setProjYZ(){
    isProjYZ = 1;
    isProjXY = 0;
    isProjXZ = 0;
    }
    void setAllProj(){
    isProjYZ = 0;
    isProjXY = 0;
    isProjXZ = 0;
    }

    //Преобразование параметров в СИ
    double getCharge(){
        return charge*1.602e-19;
    }
    double getMass(){
        return mass*1.6605e-27;
    }
    double getMgX(){
        return magnetic_x / 1000;
    }
    double getMgY(){
        return magnetic_y / 1000;
    }
    double getMgZ(){
        return magnetic_z / 1000;
    }
    double getMgGradient(){
        return magnetic_gradient / 1000;
    }

    //ТЕСТЫ
    void TestProton(){
        charge = 1; 
        mass = 1.0073f; 
        magnetic_x = 0.5f; 
        magnetic_y = 0.5f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.5f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 25000.0f; 
        st_vy = 0.0f;
        st_vz = 25000.0f;
    }
    void TestNeutron(){
        TestProton();
        charge = 0; 
    }
    void TestNegativCharge(){
        TestProton();
        charge = -1;
    }
    void TestNullMagneticVector(){
        charge = 3; 
        mass = 1.0073f; 
        magnetic_x = 0.0f; 
        magnetic_y = 0.0f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.0f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 25000.0f; 
        st_vy = 0.0f;
        st_vz = 25000.0f;
    }
    void TestNullVelocity(){
        TestProton();
        st_vx = 0.0f; 
        st_vy = 0.0f;
        st_vz = 0.0f;
    }
    void TestCircularMotion(){  //скорость перпендикулярна магнитному полю
        TestProton();
        magnetic_field_type = MagneticFieldType::Const;
        st_vx = 0.0f;
        st_vy = 0.0f;
        st_vz = 25000.0f;
    }
    void TestParallelMotion(){ // ccорость параллельна магнитному полю
        TestProton();
        magnetic_field_type = MagneticFieldType::Const;
        magnetic_y = 0.0f;
        st_vx = 25000.0f;
        st_vy = 0.0f;
        st_vz = 0.0f;
    }
    void TestHyperbolic(){
        TestProton();
        magnetic_field_type = MagneticFieldType::Hyperbolic;
        magnetic_gradient = 0.1f;
        st_x = 2.0f;
        st_y = 1.0f;
        st_z = 0.0f;
        st_vx = 10000.0f;
        st_vy = 5000.0f;
        st_vz = 17000.0f;
    }
    void TestHyperbolicAxisMotion(){//движение вдоль нулевой линии магнитного поля oZ
        TestProton();
        magnetic_field_type = MagneticFieldType::Hyperbolic;
        st_vx = 0.0f; 
        st_vy = 0.0f;
        st_vz = 25000.0f;
    }
    void TestHyperbolicFieldLineMotion(){ //движение со сокростью параллельной магнитному полю
         TestHyperbolicAxisMotion();
        st_vx = 25000.0f; 
        st_vy = 25000.0f;
        st_vz = 0.0f;
    }
    void TestHyperbolicMultiLoopMotion(){ //многолепестковая траектория
        TestNegativCharge();
        magnetic_field_type = MagneticFieldType::Hyperbolic;
    }
};

