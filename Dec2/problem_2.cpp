#include <cassert>
#include <fstream>
#include <iostream>

int main(int argc, const char *argv[1]) {
    if (argc == 1) {
        std::cerr << "Forgot the data?";
        return EXIT_FAILURE;
    }

    // Read the file into a map
    // with a frequency count
    std::ifstream data(argv[1]);
    std::string input;
    data >> input;

    // We *could* sort te string and run the old algorithm BUT we can also
    // just count the number of entries and compute from that
    uint32_t cmd_count[6]{0, 0, 0, 0, 0, 0};
    std::string roygbv = "roygbv";


    // Count incidences of each cmd
    for (auto c: input) {
        auto first_index = roygbv.find(c);
        assert(first_index != std::string::npos);
        cmd_count[first_index]++;
    }

    // Every R is worth 6 in our length count
    // For other cmds, every instance AFTER the first is worth 6.
    // We score that first
    uint32_t path_length = 0;
    path_length += cmd_count[0] * 6;
    for (auto cmd_idx = 1; cmd_idx < 6; cmd_idx++) {
        if (cmd_count[cmd_idx] > 1) {
            path_length += (cmd_count[cmd_idx] - 1) * 6;
        }
    }

    // Now we compute the lengths contributed by the first instance of each cmd
    // TO maximise our path length we want to order the colours as :
    // R V B G Y O
    // If there was at least one of each cmd then that leads to the best path length
    // The first V is worth 5, the first Y is worth 5 etc.
    // However if some entries are missing then we don't get the full 5 points and
    // need to deduct points.
    // First bump R to account for the implied R that we start onb.
    cmd_count[0]++;
    // There's likely a nice closed form for this but ...
    for (auto curr_idx = 5; curr_idx > 0; curr_idx--) {
        // If there are none of this colour/cmd, move along
        if (cmd_count[curr_idx] == 0) continue;

        // The best score happens when there is at least one of the next cmd (in ROYGBV order)
        auto preferred_prev_index = (curr_idx + 1) % 6;

        // This is worth 5
        auto path_delta = 5;

        while (path_delta > 0) {
            // If there are incidences of cmds with the preferred index,
            // quit here and use this path_delta
            if (cmd_count[preferred_prev_index] > 0) {
                break;
            }
            // Check the next instance (wrap around)
            path_delta -= 1;
            preferred_prev_index = (preferred_prev_index + 1) % 6;
        }
        path_length += path_delta;
    }

    std::cout << "Optimised path length is " << path_length << "\n";
}
