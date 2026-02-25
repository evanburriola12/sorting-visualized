#ifndef COLUMN_H
#define COLUMN_H
#include "SFML/Graphics.hpp"

class Column{
private:
    sf::RectangleShape shape;
    int value;
    int width;
public:
    Column(){}
    Column(int value,int width):value(value),width(width){
        shape.setSize(sf::Vector2f(width,value));
    }

    sf::RectangleShape renderable(){
        return shape;
    }

    void setValue(int value){
        value = value;
        shape.setSize(sf::Vector2f(width,value));
    }

    void setLocation(float x, float y){
        shape.setPosition(x,y);
    }

    void setLocationY(float y){
        shape.setPosition(shape.getPosition().x,y);
    }

    // Overload the equality operator (member function)
    bool operator==(const Column& other) const {
        return (value == other.value);
    }

    // Overload the less than operator (member function)
    bool operator<(const Column& other) const {
        // Compare x first, if equal, then compare y
        if (value != other.value) {
            return value < other.value;
        }
    }
};

bool operator!=(const Column& a, const Column& b) { return !(a == b); }
bool operator>(const Column& a, const Column& b) { return b < a; }
bool operator<=(const Column& a, const Column& b) { return !(b < a); }
bool operator>=(const Column& a, const Column& b) { return !(a < b); }

#endif