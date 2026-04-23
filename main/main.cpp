#include <nlohmann/json.hpp>
#include <cadmium/modeling/celldevs/asymm/coupled.hpp>
#include <cadmium/simulation/logger/csv.hpp>
#include <cadmium/simulation/root_coordinator.hpp>

#include "dengue_state.hpp"
#include "dengue_cell.hpp"
#include "dengue_coupled.hpp"

using namespace cadmium::celldevs;
using namespace cadmium;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0]
                  << " <asymm_config.json> [sim_time (default 365)] [log_path (default log/dengue_log.csv)]\n";
        return 1;
    }
    const std::string configFile = argv[1];
    double simTime = (argc > 2) ? std::stod(argv[2]) : 365.0;
    const std::string logPath = (argc > 3) ? argv[3] : "log/dengue_log.csv";

    std::cout << "[dengue] config:   " << configFile << "\n";
    std::cout << "[dengue] sim_time: " << simTime << " days\n";
    std::cout << "[dengue] log:      " << logPath << "\n";

    std::cout << "[dengue] building coupled model..." << std::endl;
    auto model = std::make_shared<AsymmCellDEVSCoupled<DengueState,double>>(
        "DengueModel",
        addDengueCell,
        configFile
    );
    model->buildModel();

    std::cout << "[dengue] starting simulation..." << std::endl;
    RootCoordinator root(model);
    root.setLogger<CSVLogger>(logPath, ";");
    root.start();
    root.simulate(simTime);
    root.stop();
    std::cout << "[dengue] done. wrote " << logPath << std::endl;
    return 0;
}
