#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H
#include <Algorithm.h>

class BubbleSort: public Algorithm{
public:
    sf::RenderWindow* window;
    size_t timePerIteration;

    BubbleSort();
    BubbleSort(sf::RenderWindow& window,size_t timePerIteration):window(&window),timePerIteration(timePerIteration),Algorithm(){}
    BubbleSort(sf::RenderWindow& window,size_t timePerIteration,size_t data_size):window(&window),timePerIteration(timePerIteration),Algorithm(data_size){}

    void sort() override{
        int n = data->size();
        bool swapped;
        for (int i = 0; i < n - 1; ++i) {
            swapped = false;
            // Inner loop goes through the unsorted part of the array
            for (int j = 0; j < n - i - 1; ++j) {
                // Compare adjacent elements
                if (data->at(j) > data->at(j + 1)) {
                    // Swap them if they are in the wrong order
                    std::swap(data->at(j), data->at(j + 1));
                    swapped = true;
                    for(auto& e:*data.get()){
                        e.setLocationY(window->getSize().y);
                        window->draw(e.renderable());
                        window->display();
                    }
                    sf::sleep(sf::Time(sf::seconds(timePerIteration)));
                }
            }
            // If no two elements were swapped by inner loop, then the array is sorted
            if (!swapped)
                break;
        }
    }
};

#endif