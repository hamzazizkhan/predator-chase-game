#include "predator.hpp"
#include "prey.hpp"
#include "config.hpp"
#include <SFML/Graphics.hpp>

int main()
{

    float init_angle = 145.0f;
    float radians = init_angle * M_PI / 180.0f;

    float init_x = 400.0f;
    float init_y = 300.0f;
    float init_speed = 0.5f;

    predator pred(init_x, init_y, radians, init_speed);

    prey prey(250.0f, 250.0f, init_speed);

    sf::RenderWindow window(
        sf::VideoMode({800, 600}),
        "predator");

    window.setFramerateLimit(100);

    sf::Clock gameclock;

    // for visibility
    sf::RenderTexture visibilityMask({800, 600});

    sf::ConvexShape visualCone(3);
    visualCone.setFillColor(sf::Color::White);

    while (window.isOpen())
    {
        float dt = gameclock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // visibility mask
        visualCone.setPoint(0, {pred.x, pred.y});

        visualCone.setPoint(1, {pred.left_cone_x,
                                pred.left_cone_y});

        visualCone.setPoint(2, {pred.right_cone_x,
                                pred.right_cone_y});

        // black mask
        visibilityMask.clear(sf::Color::Black);

        visibilityMask.draw(visualCone);

        visibilityMask.display();

        if(player == true){
            pred.PlayerUpdateAngle(dt);
        }
        if(prey_player == true){
            prey.PlayerUpdateAngle(dt);
        }

        window.clear(sf::Color::Black);

        // Draw all prey
        // Draw environment
        // Draw other objects

        // pred 
        sf::VertexArray predator_shape = pred.PredatorShape();
        sf::VertexArray left_cone_shape = pred.LeftPredatorConeShape();
        sf::VertexArray right_cone_shape = pred.RightPredatorConeShape();



        // prey
        sf::CircleShape circle_static_prey = prey.PreyShape();
        sf::CircleShape prey_death_radius = prey.DeathRadiusShape();
        sf::CircleShape prey_visual_radius = prey.VisualRadiusShape();


        // drawing
        if (!pred.prey_dead){
            window.draw(circle_static_prey);
            window.draw(prey_death_radius);
            window.draw(prey_visual_radius);
        }


        // visibility mask
        sf::Sprite maskSprite(visibilityMask.getTexture());

        window.draw(maskSprite, sf::BlendMultiply);

        // draw predator after visibility mask to plot it over texture.
        window.draw(predator_shape);
        window.draw(left_cone_shape);
        window.draw(right_cone_shape);

        window.display();

        // frame updates
        pred.frame(prey);

        if(!pred.prey_dead){
            prey.frame(pred);
        }

    }
}