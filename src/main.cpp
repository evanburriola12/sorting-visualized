#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <iostream>
#include <cmath>

#include <BubbleSort.h>
int main()
{
    // Create the main window
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sorting");

    std::vector<sf::RectangleShape> data;
    for(size_t i = 0; i < 60; i++){
        auto rectangle = sf::RectangleShape(sf::Vector2f(12,rand() % window.getSize().y));
        rectangle.setFillColor(sf::Color::Cyan); // Set fill color to green
        rectangle.setOutlineColor(sf::Color::Red); // Set outline color to red
        rectangle.setOutlineThickness(1.f); // Set outline thickness to 5 pixels
        rectangle.setPosition(12.f*i, window.getSize().y - rectangle.getSize().y); // Set the position
        data.push_back(rectangle);

    }

    // Parameters
    const unsigned int sampleRate = 44100;
    const double frequency = 440.0; // Hz
    const double amplitude = 30000.0; // 16-bit range
    const double duration = 2; // seconds

    std::vector<sf::Int16> samples;
    unsigned int totalSamples = duration * sampleRate;
    samples.reserve(totalSamples);

    // Generate Sine Wave Samples
    for (unsigned int i = 0; i < totalSamples; ++i) {
        double time = static_cast<double>(i) / sampleRate;
        double value = amplitude * std::sin(2 * M_PI * frequency * time);
        samples.push_back(static_cast<sf::Int16>(value));
    }

    // Load samples into SoundBuffer
    sf::SoundBuffer buffer;
    buffer.loadFromSamples(&samples[0], samples.size(), 1, sampleRate);

    // Play the sound
    sf::Sound sound;
    sound.setVolume(30);
    sound.setBuffer(buffer);
    // Start the game loop
    while (window.isOpen())
    {
        // Process events
        sf::Event event;
        while (window.pollEvent(event))
        {
            // Close window: exit
            if (event.type == sf::Event::Closed)
                window.close();
        }

        if (event.type == sf::Event::Resized) {
            // Update the view to the new size of the window
            for(size_t i = 0; i < data.size(); i++){
                auto rectangle = data.at(i);
                rectangle.setFillColor(sf::Color::Cyan); // Set fill color to green
                rectangle.setOutlineColor(sf::Color::Red); // Set outline color to red
                rectangle.setOutlineThickness(1.f); // Set outline thickness to 5 pixels
                rectangle.setPosition(12.f*i, window.getSize().y - rectangle.getSize().y); // Set the position
                data.at(i) = rectangle;
            }
            // Update the view to the new size of the window
            sf::FloatRect visibleArea(0.f, 0.f, event.size.width, event.size.height);
            window.setView(sf::View(visibleArea));
        }
        // Clear screen
        window.clear();

        int n = data.size();
        bool swapped;
        for (int i = 0; i < n - 1; ++i) {
            swapped = false;

            // Inner loop goes through the unsorted part of the array
            for (int j = 0; j < n - i - 1; ++j) {
                // Compare adjacent elements
                if (data.at(j).getSize().y > data.at(j + 1).getSize().y) {
                    // Swap them if they are in the wrong order
                    sf::RectangleShape* rect_1 = &data.at(j);
                    sf::Vector2 temp = rect_1->getSize();
                    auto rect_copy = *rect_1;
                    sf::RectangleShape* rect_2 = &data.at(j + 1);
                    // SWAPS THE DATA
                    rect_1->setSize(sf::Vector2(rect_2->getSize().x,rect_2->getSize().y));
                    rect_2->setSize(temp);
                    sound.setPitch(rect_2->getSize().y * 0.002);
                    swapped = true;
                    if(swapped){
                        for(auto& r:data){
                                r.setPosition(r.getPosition().x, window.getSize().y - r.getSize().y); // Set the position
                                window.draw(r);
                            }
                        window.display();
                        sound.play();
                    }
                    sf::sleep(sf::Time(sf::seconds(0.003)));
                    sound.stop();
                    window.clear();
                }
            }
            // If no two elements were swapped by inner loop, then the array is sorted
            if (!swapped){
                sound.stop();
                data.at(0).setFillColor(sf::Color::Green);
                window.draw(data.at(0));
                window.display();
                sf::sleep(sf::Time(sf::seconds(0.005)));
                for(size_t i = 1; i < data.size(); i++){
                    sf::RectangleShape* prev = &data.at(i-1);
                    prev->setFillColor(sf::Color::Cyan);
                    sf::RectangleShape* r = &data.at(i);
                    r->setFillColor(sf::Color::Green);
                    for(auto& r:data){
                        window.draw(r);
                    }
                    sound.setPitch(r->getSize().y * 0.002);
                    window.display();
                    sound.play();

                    sf::sleep(sf::Time(sf::seconds(0.01)));
                    sound.stop();
                    window.clear();
                }
                while(true){
                    while (window.pollEvent(event))
                    {
                        // Close window: exit
                        if (event.type == sf::Event::Closed){
                            window.close();
                            return EXIT_SUCCESS;
                        }
                    }
                }
            }
        }        
    }

    return EXIT_SUCCESS;
}