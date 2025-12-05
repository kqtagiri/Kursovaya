#ifndef ABSTRACT_H
#define ABSTRACT_H

#include <string>

class IEntity {
public:
    virtual ~IEntity() = default;
    virtual void DisplayInfo() const = 0;
    virtual std::string GetType() const = 0;
};

#endif