#include "AirspaceSystem.h"
#include "ConsoleUI.h"

int main() {
    AirspaceSystem sys;

    sys.addFlight(Flight("MS101", "EgyptAir", "CAI", "DXB", 5, 5, 30000, 520, 25, 3));
    sys.addFlight(Flight("EK202", "Emirates", "DXB", "LHR", 6, 6, 30500, 540, 15, 2));
    sys.addFlight(Flight("QR303", "QatarAir", "DOH", "CDG", 14, 14, 25000, 500, 10, 1));
    sys.addFlight(Flight("SV404", "Saudia", "JED", "IST", 15, 13, 25400, 490, 30, 3));
    sys.addFlight(Flight("LH505", "Lufthansa", "FRA", "CAI", 2, 16, 35000, 560, 45, 2));
    sys.addFlight(Flight("TK606", "Turkish", "IST", "RUH", 18, 3, 20000, 480, 55, 3));

    ConsoleUI ui(sys);
    ui.run();

    return 0;
}
