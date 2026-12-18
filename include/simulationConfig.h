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

    // double getMagneticVector(){
    //     return  / 1000;
    // }
    double getCharge(){
        return charge*1.602e-19;
    }
    double getMass(){
        return mass*1.6605e-27;
    }
    // float getW(){
    //     return this->getCharge() / this->getMass();
    // }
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

    void TestProton(){
        charge = 1; 
        mass = 1.0073f; 
        magnetic_x = 0.5f; 
        magnetic_y = 0.0f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.5f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 10000.0f; 
        st_vy = 0.0f;
        st_vz = 17000.0f;
    }
    void TestNeutron(){
        charge = 0; 
        mass = 1.0073f; 
        magnetic_x = 0.5f; 
        magnetic_y = 0.0f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.5f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 25000.0f; 
        st_vy = 0.0f;
        st_vz = 25000.0f;
    }
    void TestNegativCharge(){
        charge = -3; 
        mass = 4.0f; 
        magnetic_x = 0.5f; 
        magnetic_y = 0.0f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.5f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 25000.0f; 
        st_vy = 0.0f;
        st_vz = 25000.0f;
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
        charge = 1; 
        mass = 1.0073f; 
        magnetic_x = 0.5f; 
        magnetic_y = 0.0f; 
        magnetic_z = 0.0f; 
        magnetic_gradient = 0.5f;
        st_x = 0.0f; 
        st_y = 0.0f;
        st_z = 0.0f;
        st_vx = 0.0f; 
        st_vy = 0.0f;
        st_vz = 0.0f;
    }
};

