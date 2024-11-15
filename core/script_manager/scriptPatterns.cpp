#include "scriptPatterns.h"

namespace script_pattern {

    std::vector<std::pair<bool, TypeOfPick>> first_pick_pattern = {
        // ban phase
       /* {true, TypeOfPick::Ban},
        {false, TypeOfPick::Ban},
        {true, TypeOfPick::Ban},
        {false, TypeOfPick::Ban},*/
        // pick phase
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        // second ban phase
        {false, TypeOfPick::Ban},
        {true, TypeOfPick::Ban},
        // pick second phase
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
    };

    std::vector<std::pair<bool, TypeOfPick>> second_pick_pattern = {
        // ban phase
        {false, TypeOfPick::Ban},
        {true, TypeOfPick::Ban},
        {false, TypeOfPick::Ban},
        {true, TypeOfPick::Ban},
        // pick phase
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        // second ban phase
        {true, TypeOfPick::Ban},
        {false, TypeOfPick::Ban},
        // pick second phase
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {false, TypeOfPick::Pick},
        {true, TypeOfPick::Pick},
    };
}
