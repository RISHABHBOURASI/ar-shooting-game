#include <opencv2/opencv.hpp>
#include <SFML/Graphics.hpp>
#include <vector>

int main() {
    cv::VideoCapture cap(0);
    if(!cap.isOpened()) return -1;

    sf::RenderWindow window(sf::VideoMode(640,480), "AR Shooting Game");

    // Targets
    sf::CircleShape target(20);
    target.setFillColor(sf::Color::Red);
    sf::Vector2f targetPos(300,200);

    while(window.isOpen()){
        sf::Event event;
        while(window.pollEvent(event))
            if(event.type==sf::Event::Closed) window.close();

        // Capture camera frame
        cv::Mat frame;
        cap >> frame;
        if(frame.empty()) break;
        cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);

        sf::Texture texture;
        texture.create(frame.cols, frame.rows);
        texture.update(frame.ptr());

        sf::Sprite cameraSprite(texture);

        // Update target position (random movement)
        targetPos.x += (rand()%5-2);
        targetPos.y += (rand()%5-2);
        target.setPosition(targetPos);

        // Render
        window.clear();
        window.draw(cameraSprite);
        window.draw(target);
        window.display();
    }
}
