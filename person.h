#ifndef PERSON_H
#define PERSON_H

class Person
{
    // create parameters to track
    private:
        bool alive;
        double aim;
        int wins; 

    public:
    // person constructor
        Person(bool Alive, double Aim) : alive(Alive), aim(Aim), wins(0) {}

        // checks if alive or dead
        bool isAlive() const{
            return alive;
        }
        // checks the aim of person
        double getAim() const{
            return aim;
        }

        // checks wins
        int getWins() const{
            return wins;
        }

        void setAlive(bool a){
            alive = a;
        }
        void addWins(){
            wins++;
        }
};
#endif