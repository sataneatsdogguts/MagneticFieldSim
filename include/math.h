#pragma once
#include <glm/vec3.hpp>
#include <glm/mat2x3.hpp>
#include <glm/trigonometric.hpp>


glm::vec3 getVelocityAnalytical(double time, glm::vec3 startVelocity, double w);
glm::vec3 getCoordAnalytical(double time, glm::vec3 startVelocity, glm::vec3 startCoord, double w);

glm::mat2x3 getState(glm::mat2x3 startMotionEquation, double w);
glm::mat2x3 getState_RK4(glm::mat2x3 startMotionEquation, int N, double t0, double t_end, double w);
