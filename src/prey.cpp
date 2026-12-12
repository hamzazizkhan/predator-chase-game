#include "config.hpp"
#include "predator.hpp"
#include "prey.hpp"

#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <random>
#include <optional>



void prey::InitialVelocityUpdate()
{
    vx = std::cos(angle) * speed;
    vy = std::sin(angle) * speed;
}

void prey::CheckScreenEdge()
{
    edge_dx = 0.0f;
    edge_dy = 0.0f;

    if (x < leftmargin)
        edge_dx = 1.0f;

    if (x > rightmargin)
        edge_dx = -1.0f;

    if (y < topmargin)
        edge_dy = 1.0f;

    if (y > bottommargin)
        edge_dy = -1.0f;

}


void prey::ScreenEdge()
{
    if (edge_dx != 0.0f || edge_dy != 0.0f)
    {
        angle = std::atan2(edge_dy, edge_dx) + edge_turn_factor;
        InitialVelocityUpdate();
    }
}

float prey::GenerateRandomTurnFactor(){
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<float> dist(-0.05f, 0.05f);

    float new_turn_factor = dist(gen);

    return new_turn_factor;
}

void prey::UpdateTurnFactor(){
    turn_factor = GenerateRandomTurnFactor(); 
}

void prey::UpdateRandomAngle()
{
    UpdateTurnFactor();
    angle = angle + turn_factor;
}

void prey::UpdateAngleAndSpeed(predator& pred){
    // case when not in edge and pred detected
    if(edge_dx == 0.0f and edge_dy == 0.0f){
        if (pred_detected){
            // change angle to point toward prey
            repulsion(pred);
            // change speed
            speed = attraction_speed;
        }else{
            speed = original_speed;
        }
    }

    // case when on edge
    if (edge_dx != 0.0f || edge_dy != 0.0f)
    {
        angle = std::atan2(edge_dy, edge_dx) + 5.0f;
        // InitialVelocityUpdate();
    }
}


void prey::UpdateVelocity()
{

    vx = std::cos(angle) * speed;
    vy = std::sin(angle) * speed;
}


void prey::UpdatePosition()
{
    x = x + vx;
    y = y + vy;
}



prey::prey(float start_x, float start_y, float start_speed) : x(start_x),
                                            y(start_y),
                                            speed(start_speed),
                                            original_speed(start_speed),
                                            attraction_speed(speed + 0.5f),
                                            radius(20.0f),
                                            death_radius(10.0f),
                                            visual_radius(100.0f),
                                            turn_factor(2.0f),
                                            pred_detected(false),
                                            angle(45.0f),
                                            prey_move(false)
{
    angle = angle * M_PI/180.0f;
}

sf::CircleShape prey::PreyShape(){

    sf::Vector2<float> prey_pos = {
        x,
        y};

    sf::CircleShape circle_static_prey(radius);

    circle_static_prey.setOrigin({radius, radius});

    circle_static_prey.setPosition(prey_pos);

    return circle_static_prey;
}

sf::CircleShape prey::DeathRadiusShape (){

    sf::Vector2<float> prey_pos = {
        x,
        y};

    sf::CircleShape prey_death_radius(death_radius);
    prey_death_radius.setOrigin({death_radius, death_radius});
    prey_death_radius.setPosition(prey_pos);

    prey_death_radius.setFillColor(sf::Color::Transparent);
    prey_death_radius.setOutlineColor(sf::Color::Red);
    prey_death_radius.setOutlineThickness(2.f);

    return prey_death_radius;
}

sf::CircleShape prey::VisualRadiusShape (){

    sf::Vector2<float> prey_pos = {
        x,
        y};

    sf::CircleShape prey_visual_radius(visual_radius);
    prey_visual_radius.setOrigin({visual_radius, visual_radius});
    prey_visual_radius.setPosition(prey_pos);

    prey_visual_radius.setFillColor(sf::Color::Transparent);
    prey_visual_radius.setOutlineColor(sf::Color::Red);
    prey_visual_radius.setOutlineThickness(2.f);

    return prey_visual_radius;
}


void prey::frame(predator& pred)
{
    // simulation
    if(!prey_player){
        CheckScreenEdge();
        PredatorDetection(pred);
        UpdateAngleAndSpeed(pred);
        UpdateVelocity();
        UpdatePosition();
    }else{ // player
        if(prey_move){
            CheckScreenEdge();
            UpdateVelocity();
            UpdatePosition();
        }
    }

}

void prey::PredatorDetection(predator& pred){
    float squared_distance = std::pow(x - pred.x, 2) + std::pow(y - pred.y, 2);

    pred_detected = squared_distance <= visual_radius * visual_radius ;
}

void prey::repulsion(predator& pred){
    float direction_vec_x =  x - pred.x ;
    float direction_vec_y =  y - pred.y ;

    angle = std::atan2(direction_vec_y, direction_vec_x);
}

void prey::PlayerUpdateAngle(float dt){
    if(prey_move){
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)){
            angle -= turn_factor * dt;
        }else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
            angle += turn_factor * dt;
        }

        // stopping prey
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)){
            prey_move = false;
        }
    }else{
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
            prey_move = true;
        }
    }
}