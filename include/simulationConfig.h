#pragma once

#include "physics.h"
struct SimulationConfig {
    // параметры particle
    float charge = Consts::ELECTRON_CHARGE;
    float mass = Consts::PROTON_MASS;
    float magnetic_vector = Consts::MAGNETIC_VECTOR;
    float st_x = 0.0f;
    float st_y = 0.0f;
    float st_z = 0.0f;
    float st_vx = 100000.0f;
    float st_vy = 0.0f;
    float st_vz = 50000.0f;

    // cостояние симуляции
    bool isRunning = 0;
    bool isProjXY = 0;
    bool isProjXZ = 0;
    bool isProjYZ = 0;
    // bool showFieldLines = 0;
    
    //метод для сброса параметров
    void ResetToDefaults() {
        *this = SimulationConfig{};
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
};

