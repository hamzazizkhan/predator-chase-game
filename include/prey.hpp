#pragma once

#include <SFML/Graphics.hpp>

class predator;

class prey
{
private:
    void InitialVelocityUpdate();

    void CheckScreenEdge();


    void ScreenEdge();

    float GenerateRandomTurnFactor();

    void UpdateTurnFactor();

    void UpdateRandomAngle();

    void UpdateAngleAndSpeed(predator& pred);


    void UpdateVelocity();


    void UpdatePosition();

public:
    float x;
    float y;

    float radius;
    float death_radius;
    float visual_radius;

    float turn_factor;
    float angle;

    const float original_speed; 
    float speed;
    float attraction_speed;

    float constant_angle;

    float vx;
    float vy;

    float edge_dx;
    float edge_dy;

    bool pred_detected;
    bool prey_move;


    prey(float start_x, float start_y, float start_speed);

    sf::CircleShape PreyShape();

    sf::CircleShape DeathRadiusShape ();

    sf::CircleShape VisualRadiusShape ();

    void PredatorDetection(predator& pred);

    void repulsion(predator& pred);

    void frame(predator& pred);

    void PlayerUpdateAngle(float dt);
};