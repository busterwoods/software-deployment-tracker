/*
 * Software Tracker
 *
 * Main Driver
 * dresti, kaesti, snrams, trwood
 */
#include <memory>

#include "myApp.h"

int
main(int argc, char** argv)
{
    return Wt::WRun(argc, argv, [](const Wt::WEnvironment& env) {
        return std::make_unique<myApp>(env);
    });
}
