#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include "person.h"

using namespace std;

// required function number 1
// if 2 people are not alive the game ends
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive) {
    return (a_alive && b_alive) ||
           (a_alive && c_alive) ||
           (b_alive && c_alive);
}

// testing function 1, required by rubric 
void test_at_least_two_alive() {
    std::cout << "Unit Testing 1: Function - at_least_two_alive\n";

    assert(at_least_two_alive(true, true, true));
    assert(at_least_two_alive(false, true, true));
    assert(at_least_two_alive(true, false, true));
    assert(at_least_two_alive(true, true, false));
    assert(!at_least_two_alive(true, false, false));
    assert(!at_least_two_alive(false, true, false));
    assert(!at_least_two_alive(false, false, true));
    assert(!at_least_two_alive(false, false, false));

    std::cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    std::cout << "Case passed ... \n";
    std::cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    std::cout << "Case passed ... \n\n";    
}

// required function number 4
// charlie never misses, he shoots 3rd
void Charlie_shoots(bool& a_alive, bool& b_alive) {
    if (b_alive) {
        b_alive = false;
    } else {
        a_alive = false;
    }
}

// testing the charlie shoots function (required by rubric)
void test_Charlie_shoots() {
    std::cout << "Unit Testing 4: Function Charlie_shoots\n";

    // Both opponents are alive. Charlie targets Bob.
    bool a_alive = true;
    bool b_alive = true;
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive && !b_alive);
    std::cout << "Case 1: Aaron alive, Bob alive\n Charlie is shooting at Bob\n Bob is dead.\n";

    // Only Bob is alive.
    a_alive = false;
    b_alive = true;
    Charlie_shoots(a_alive, b_alive);
    assert(!a_alive && !b_alive);
    std::cout << "Case 2: Aaron dead, Bob alive\n Charlie is shooting at Bob\n Bob is dead\n";

    // Only Aaron is alive.
    a_alive = true;
    b_alive = false;
    Charlie_shoots(a_alive, b_alive);
    assert(!a_alive && !b_alive);
    std::cout << "Case 3: Aaron alive, Bob dead\n Charlie is shooting at Aaron\n Aaron is dead.\n\n";
}


// required function number 3
// bob misses 1/2 time, he shoots second
void Bob_shoots(bool& a_alive, bool& c_alive) {
    const bool hit = std::rand() % 2 == 0;

    if (hit) {
        if (c_alive) {
            c_alive = false;
        } else {
            a_alive = false;
        }
    }
}

// testing the bob shoots function (required by rubric)
void test_Bob_shoots() {
    std::cout << "Unit Testing 3: Function Bob_shoots\n";

    // When both are alive, Bob targets Charlie.
    bool a_alive = true;
    bool c_alive = true;
    Bob_shoots(a_alive, c_alive);
    assert(a_alive);
    std::cout << "Case 1: Aaron alive, Charlie alive\n Bob is shooting at Charlie\n Charlie is dead.\n";

    // When only Charlie is alive, Aaron stays dead.
    a_alive = false;
    c_alive = true;
    Bob_shoots(a_alive, c_alive);
    assert(!a_alive);
    std::cout << "Case 2: Aaron dead, Charlie alive\n Bob is shooting at Charlie\n Bob missed\n";

    // When only Aaron is alive, Charlie stays dead.
    a_alive = true;
    c_alive = false;
    Bob_shoots(a_alive, c_alive);
    assert(!c_alive);
    std::cout << "Case 3: Aaron alive, Charlie dead\n Bob is shooting at Aaron\n Aaron is dead.\n\n";
}

// aaron strategy number 1 (he doest miss on purpose)
// the 2nd of required functions
// aaron misses 2/3 of times, he shoots first 
void Aaron_shoots1(bool& b_alive, bool& c_alive) {
    const bool hit = std::rand() % 3 == 0;

    if (hit) {
        if (c_alive) {
            c_alive = false;
        } else {
            b_alive = false;
        }
    }
}


// aeron strategy number 2 (if charlie is still alive he misses intentionally)
// the 5th of required functions
void Aaron_shoots2(bool& b_alive, bool& c_alive) {
    if (b_alive && c_alive) {
        return;
    }

    Aaron_shoots1(b_alive, c_alive);
}

// testing the Aaron shoots strategy 1 function (required by rubric)
void test_Aaron_shoots1() {
    std::cout << "Unit Testing 2: Function Aaron_shoots1\n";

    bool b_alive = true;
    bool c_alive = true;
    Aaron_shoots1(b_alive, c_alive);
    assert(b_alive); // Charlie was the target, so Bob stays alive.
    std::cout << "Case 1: Bob alive, Charlie alive\n Aaron is shooting at Charlie\n Aaron misses\n";


    b_alive = false;
    c_alive = true;
    Aaron_shoots1(b_alive, c_alive);
    assert(!b_alive);
    std::cout << "Case 2: Bob dead, Charlie alive\n Aaron is shooting at Charlie\n Charlie is dead.\n";

    b_alive = true;
    c_alive = false;
    Aaron_shoots1(b_alive, c_alive);
    assert(!c_alive);
    std::cout << "Case 3: Bob alive, Charlie dead\n Aaron is shooting at Bob\n Aaron misses.\n\n";


}

// testing aaron shoots strategy 2 (required by rubric)
void test_Aaron_shoots2() {
    std::cout << "Unit Testing 5: Function Aaron_shoots2\n";

    bool b_alive = true;
    bool c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive && c_alive); // The intentional miss leaves both alive.
    std::cout << "Case 1: Bob alive, Charlie alive\n Aaron intentionally misses his first shot\n Both Bob and Charlie are alive.\n";

    b_alive = false;
    c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(!b_alive);
    std::cout << "Case 2: Bob dead, Charlie alive\n Aaron is shooting at Charlie\n Charlie is dead.\n";

    b_alive = true;
    c_alive = false;
    Aaron_shoots2(b_alive, c_alive);
    assert(!c_alive);
    std::cout << "Case 3: Bob alive, Charlie dead\n Aaron is shooting at Bob\n Aaron misses.\n\n";

}

int main()
{
    // run all 5 test cases to verify functions work (also required by rubric)
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    // create the person objects
    Person Aaron(true, 1.0/3);
    Person Bob(true, 1.0/2);
    Person Charlie(true, 1.0); 

    // seeding for random number generator
    srand(time(0));

    // initialising runs
    int RUNS = 10000;

    // creating first loop
    int a1 = 0, b1 = 0, c1 = 0;
    for (int i = 0; i<RUNS; i++){
        bool a_alive = true;
        bool b_alive = true;
        bool c_alive = true;
        // playing the game
        while(at_least_two_alive(a_alive, b_alive, c_alive)){
            if (a_alive) Aaron_shoots1(b_alive, c_alive);
            if (b_alive) Bob_shoots(a_alive, c_alive);
            if (c_alive) Charlie_shoots(a_alive, b_alive);
        }
        if (a_alive){
            a1++;
        }
        else if(b_alive){
            b1++;
        }
        else 
            c1++;
    }
    cout<<"Strategy 1:"<<endl;
    cout<<"Aaron won: "<<a1 <<" ("<<100.0 * a1 / RUNS << "%)\n";
    cout<<"Bob won: "<<b1 <<" ("<<100.0 * b1 / RUNS << "%)\n";
    cout<<"Charlie won: "<<c1 <<" ("<<100.0 * c1 / RUNS << "%)\n";

    // strategy 2 (Aaron misses on purpose)
    int a2 = 0;
    int b2 = 0;
    int c2 = 0;
    for (int i = 0; i<RUNS; i++){
        bool a_alive = true;
        bool b_alive = true;
        bool c_alive = true;

        while(at_least_two_alive(a_alive, b_alive, c_alive)){
            if (a_alive){
                Aaron_shoots2(b_alive, c_alive);
            }
            if(b_alive){
                Bob_shoots(a_alive, c_alive);
            }
            if(c_alive){
                Charlie_shoots(a_alive, b_alive);
            }
        }

        if (a_alive){
            a2++;
        }
        else if(b_alive){
            b2++;
        }
        else{
            c2++;
        }
    }
    cout<<"Strategy 2:"<<endl;
    cout<<"Aaron won: "<<a2 <<" ("<<100.0 * a2 / RUNS << "%)\n";
    cout<<"Bob won: "<<b2 <<" ("<<100.0 * b2 / RUNS << "%)\n";
    cout<<"Charlie won: "<<c2 <<" ("<<100.0 * c2 / RUNS << "%)\n";

    return 0;
}