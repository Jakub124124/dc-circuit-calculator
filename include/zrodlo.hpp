//
// Created by jakub on 5.12.2026.
//

#ifndef DCCIRCUITCALCULATOR_ZRODLO_HPP
#define DCCIRCUITCALCULATOR_ZRODLO_HPP

class Zrodlo {
public:
    explicit Zrodlo(double napiecie);
    double napiecie() const;

private:
    double napiecie_;
};

#endif //DCCIRCUITCALCULATOR_ZRODLO_HPP