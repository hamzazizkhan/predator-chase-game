#pragma once

#include <SFML/Graphics.hpp>

class prey;

class predator
{
private:
    void ScreenEdge();

    float GenerateRandomAngle();

    float GenerateRandomTurnFactor();

    float AngleRadians(float angle_degrees);

    void InitialVelocityUpdate();
    
    void UpdateConePosition();

    void UpdateWingsPosition();


    void UpdateTurnFactor();

    void UpdateRandomAngle();

    void UpdatePosition();

    void UpdateVelocityPlayer(prey& prey);

    void UpdateVelocity(prey& prey);

    void attraction(prey& prey);

    void UpdatePreyDead(prey& prey);

public:
    float width;
    float height;

    const float left_x;
    const float left_y;
    const float right_x;
    const float right_y;

    const float wing_size;
    const float cone_length;
    const float cone_width;

    const float original_speed; 
    float speed;
    float attraction_speed;

    float cone_head_x;
    float cone_head_y;
    float left_cone_x;
    float left_cone_y;
    float right_cone_x;
    float right_cone_y;

    float left_pos_x;
    float left_pos_y;
    float right_pos_x;
    float right_pos_y;

    float angle;
    float constant_angle;

    float turn_factor;
    float attraction_scale;

    float x;
    float y;
    float vx;
    float vy;

    bool prey_dead;
    bool pred_move;


    predator(float start_x, float start_y, float start_angle, float start_speed);

    sf::VertexArray PredatorShape();

    sf::VertexArray LeftPredatorConeShape();

    sf::VertexArray RightPredatorConeShape();

    void frame(prey& prey);

    bool PreyDetection(prey& prey);

    void PlayerUpdateAngle(float dt);
};