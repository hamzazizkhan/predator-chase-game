#include "prey.hpp"
#include "predator.hpp"
#include "config.hpp"

#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <random>
#include <optional>


void predator::ScreenEdge()
{
    float dx = 0.0f;
    float dy = 0.0f;

    if (x < leftmargin)
        dx = 1.0f;

    if (x > rightmargin)
        dx = -1.0f;

    if (y < topmargin)
        dy = 1.0f;

    if (y > bottommargin)
        dy = -1.0f;

    if (dx != 0.0f || dy != 0.0f)
    {
        angle = std::atan2(dy, dx) + edge_turn_factor;
        InitialVelocityUpdate();
    }
}


float predator::GenerateRandomAngle()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<float> dist(0.0f, 360.0f);

    float new_angle = dist(gen);
    float radians = new_angle * M_PI / 180.0f;

    return radians;
}

float predator::GenerateRandomTurnFactor(){
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<float> dist(-0.05f, 0.05f);

    float new_turn_factor = dist(gen);

    return new_turn_factor;
}

float predator::AngleRadians(float angle_degrees)
{
    float radians = angle_degrees * M_PI / 180.0f;
    return radians;
}

void predator::InitialVelocityUpdate()
{
    vx = std::cos(angle) * speed;
    vy = std::sin(angle) * speed;
}

void predator::UpdateConePosition(){
    float normalised_vx = vx/speed; 
    float normalised_vy = vy/speed; 

    float forward_vx = normalised_vx;
    float forward_vy = normalised_vy;

    float perpendicular_vx = normalised_vy * cone_width;
    float perpendicular_vy = -normalised_vx * cone_width;

    float right_wing_vx = forward_vx + perpendicular_vx;
    float right_wing_vy = forward_vy + perpendicular_vy;

    float left_wing_vx = forward_vx - perpendicular_vx;
    float left_wing_vy = forward_vy - perpendicular_vy;

    right_cone_x = x + (right_wing_vx * cone_length);
    right_cone_y = y + (right_wing_vy * cone_length);

    left_cone_x =  x + (left_wing_vx  * cone_length);
    left_cone_y =  y + (left_wing_vy  * cone_length);
}

void predator::UpdateWingsPosition()
{

    float normalised_vx = vx/speed; 
    float normalised_vy = vy/speed; 

    float backward_vx = -normalised_vx;
    float backward_vy = -normalised_vy;

    float perpendicular_vx = normalised_vy;
    float perpendicular_vy = -normalised_vx;

    float right_wing_vx = backward_vx + perpendicular_vx;
    float right_wing_vy = backward_vy + perpendicular_vy;

    float left_wing_vx = backward_vx - perpendicular_vx;
    float left_wing_vy = backward_vy - perpendicular_vy;

    right_pos_x = x + (right_wing_vx * wing_size);
    right_pos_y = y + (right_wing_vy * wing_size);

    left_pos_x =  x + (left_wing_vx  * wing_size);
    left_pos_y =  y + (left_wing_vy  * wing_size);
}


void predator::UpdateTurnFactor(){
    turn_factor = GenerateRandomTurnFactor(); 
}

void predator::UpdateRandomAngle()
{
    UpdateTurnFactor();
    angle = angle + turn_factor;
}

void predator::UpdatePosition()
{
    x = x + vx;
    y = y + vy;
}

void predator::UpdateVelocityPlayer(prey& prey)
{
    if (PreyDetection(prey)){
        // change speed
        speed = attraction_speed;
    }else{
        speed = original_speed;
    }

    vx = std::cos(angle) * speed;
    vy = std::sin(angle) * speed;
}

void predator::UpdateVelocity(prey& prey)
{
    if (PreyDetection(prey)){
        // change angle to point toward prey
        attraction(prey);
        // change speed
        speed = attraction_speed;
    }else{
        speed = original_speed;
    }

    vx = std::cos(angle) * speed;
    vy = std::sin(angle) * speed;
}

void predator::attraction(prey& prey){
    float direction_vec_x = prey.x - x;
    float direction_vec_y = prey.y - y;

    angle = std::atan2(direction_vec_y, direction_vec_x);
}

void predator::UpdatePreyDead(prey& prey){
    float squared_distance = std::pow(x - prey.x, 2) + std::pow(y - prey.y, 2);

    if (squared_distance <= (prey.death_radius * prey.death_radius)){
        prey_dead = true;
    }

}


sf::VertexArray predator::PredatorShape()
{
    sf::VertexArray shape(sf::PrimitiveType::LineStrip, 3);

    shape[0].position = {left_pos_x, left_pos_y};
    shape[1].position = {x, y};
    shape[2].position = {right_pos_x, right_pos_y};

    shape[0].color = sf::Color::Green;
    shape[1].color = sf::Color::Green;
    shape[2].color = sf::Color::Green;
    return shape;
}

sf::VertexArray predator::LeftPredatorConeShape(){
    sf::VertexArray shape (sf::PrimitiveType::LineStrip, 2);

    shape[0].position = {x, y};
    shape[1].position = {left_cone_x, left_cone_y};

    shape[0].color = sf::Color::Red;
    shape[1].color = sf::Color::Red;

    return shape;
}

sf::VertexArray predator::RightPredatorConeShape(){
    sf::VertexArray shape (sf::PrimitiveType::LineStrip, 2);

    shape[0].position = {x, y};
    shape[1].position = {right_cone_x, right_cone_y};

    shape[0].color = sf::Color::Red;
    shape[1].color = sf::Color::Red;

    return shape;
}

void predator::frame(prey& prey)
{
    if(!player){
        UpdateRandomAngle();
        UpdateVelocity(prey);
        ScreenEdge();
        UpdatePosition();
        UpdateWingsPosition();
        UpdateConePosition();
        UpdatePreyDead(prey);
    }

    if(player){
        if(pred_move){
            UpdateVelocityPlayer(prey);
            // ScreenEdge();
            UpdatePosition();
            UpdateWingsPosition();
            UpdateConePosition();
            UpdatePreyDead(prey);
        }
    }
}

bool predator::PreyDetection(prey& prey){
    // x,y to left cone
    float head_to_left_x = left_cone_x - x;
    float head_to_left_y = left_cone_y - y;

    // left cone to right cone
    float left_to_right_x = right_cone_x - left_cone_x;
    float left_to_right_y = right_cone_y - left_cone_y;

    // right cone to x,y
    float right_to_head_x = x - right_cone_x;
    float right_to_head_y = y - right_cone_y;

    // x,y (A) to prey(P)
    float AP_x = prey.x -x; 
    float AP_y = prey.y -y; 

    // left cone to prey
    float BP_x = prey.x - left_cone_x;
    float BP_y = prey.y - left_cone_y;

    // right cone to prey
    float CP_x = prey.x - right_cone_x;
    float CP_y = prey.y - right_cone_y;

    //multiply all three to determine sign
    float sign_A = (head_to_left_x * AP_y) - (head_to_left_y * AP_x);

    float sign_B = (left_to_right_x * BP_y) - (left_to_right_y * BP_x);

    float sign_C = (right_to_head_x * CP_y) - (right_to_head_y * CP_x);

    bool has_negative = (sign_A < 0) || (sign_B < 0) || (sign_C < 0);
    bool has_positive = (sign_A > 0) || (sign_B > 0) || (sign_C > 0);

    return !(has_negative && has_positive);
}



predator::predator(float start_x, float start_y, float start_angle, float start_speed) : x(start_x),
                                                                                y(start_y),
                                                                                angle(start_angle),
                                                                                speed(start_speed),
                                                                                original_speed(start_speed),
                                                                                constant_angle(start_angle),
                                                                                left_x(-25.0f),
                                                                                left_y(25.0f),
                                                                                right_x(25.0f),
                                                                                right_y(25.0f),
                                                                                width(25.0f),
                                                                                height(25.0f),
                                                                                wing_size(10.0f),
                                                                                turn_factor(2.0f),
                                                                                cone_length(200.0f),
                                                                                cone_width(1.0f),
                                                                                attraction_scale(0.02f),
                                                                                attraction_speed(speed + 2.0f),
                                                                                prey_dead(false),
                                                                                pred_move(false)
{
    InitialVelocityUpdate();

    left_pos_x = x + left_x;
    left_pos_y = y + left_y;

    right_pos_x = x + right_x;
    right_pos_y = y + right_y;

    UpdateConePosition();

}

void predator::PlayerUpdateAngle(float dt){
    if(pred_move){
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)){
            angle -= turn_factor * dt;
        }else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
            angle += turn_factor * dt;
        }

        // stopping prey
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)){
            pred_move = false;
        }
    }else{
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
            pred_move = true;
        }
    }
}