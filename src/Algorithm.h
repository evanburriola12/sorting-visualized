#ifndef ALGORITHM_H
#define ALGORITHM_H

#include <vector>
#include <stdlib.h>
#include <memory>
#include "Column.h"

class Algorithm{
public:
    std::unique_ptr<std::vector<Column>> data;
    Algorithm(){
        for(size_t i = 0; i < 20; i++){
            data->push_back(Column(10,rand()));
            data->at(i).setLocation(i*10,0);
        }
    }

    Algorithm(size_t data_size){
        for(size_t i = 0; i < data_size; i++){
            data->push_back(Column(10,rand()));
            data->at(i).setLocation(i*10,0);
        }
    }

    ~Algorithm(){

    }

    virtual void sort() = 0;
};

#endif