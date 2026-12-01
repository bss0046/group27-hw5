#include <iostream>

using namespace std;

class Person()
{
    private:
        bool alive;
        double aim;

    public:
        LIVING(bool Alive){
            alive = Alive;
        }

        ACCURACY(double Aim){
            aim = Aim;
        }

        bool isALive(){
            if (alive == true){
                return true;
            }
            else{
                return false;
            }
        }
}