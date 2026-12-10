#include "headers/Equipement.h"
#include "headers/Intervention.h"
#include "headers/MaintenancePlan.h"
#include "headers/Pump.h"
#include "headers/Compressor.h"
#include "headers/Conveyor.h"
#include "headers/UncatalogedEquipement.h"
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

int main() {
    Pump pump("eqp-0003", "KSB-200", "Atelier Nord", "2027-03-14", 2019, 19200.0, 4.0, false, 2);
    Compressor compressor("eqp-0001", "jolicompresseur", "Atelier Sud", "2026-06-01", 2015, 5000.0, 2.0, true, 2);
    Conveyor conveyor("eqp-0002", "joliconvoyeur", "Atelier Est", "2026-01-20", 2020, 1000.0, 1.0, false, 10);

    Intervention intervention1("2026-01-02", "Martin", 1.0, false);
    Intervention intervention2("2026-03-14", "Dupont", 2.5, true);
    Intervention intervention3("2026-02-20", "Durand", 0.5, false);

    cout << intervention1 << endl;
    cout << intervention2 << endl;
    cout << boolalpha << (intervention1 < intervention2) << " " << (intervention2 < intervention1) << endl;
    cout << endl;

    pump.addIntervention(&intervention2);
    pump.addIntervention(&intervention1);
    pump.addIntervention(&intervention3);
    compressor.addIntervention(&intervention3);

    for (size_t i = 0; i < 3; ++i) {
        cout << "Pump intervention " << i << " : " << pump[i] << endl;
    }
    cout << "Pump total downtime : " << pump.totalDowntime() << "h" << endl;
    cout << "Pump last intervention : " << pump.lastIntervention() << endl;
    cout << "Compressor last intervention : " << compressor.lastIntervention() << endl;

    try {
        cout << pump[3] << endl;
    } catch (const out_of_range &e) {
        cout << "Exception : " << e.what() << endl;
    }
    try {
        cout << conveyor[0] << endl;
    } catch (const out_of_range &e) {
        cout << "Exception : " << e.what() << endl;
    }
    try {
        cout << conveyor.lastIntervention() << endl;
    } catch (const out_of_range &e) {
        cout << "Exception : " << e.what() << endl;
    }
    cout << "Conveyor total downtime : " << conveyor.totalDowntime() << "h" << endl;
    cout << endl;

    MaintenancePlan plan("Atelier");

    cout << plan.addEquipments(&pump) << " " << plan.addEquipments(&compressor) << " "
         << plan.addEquipments(&conveyor) << endl;
    Pump copie(pump);
    cout << "Duplicate : " << plan.addEquipments(&copie) << ", null : " << plan.addEquipments(nullptr) << endl;
    cout << "Copy last intervention : " << copie.lastIntervention() << endl;
    cout << endl;

    plan.listEquipments();
    cout << endl;

    cout << "Search eqp-0001 : " << plan.searchEquipmentById("eqp-0001")->getType() << endl;
    cout << "Search eqp-9999 : " << plan.searchEquipmentById("eqp-9999") << endl;
    cout << "Average Pump : " << plan.averageOperatingHoursByType("Pump") << "h" << endl;
    cout << "Average Conveyor : " << plan.averageOperatingHoursByType("Conveyor") << "h" << endl;
    cout << "Average Unknown : " << plan.averageOperatingHoursByType("Unknown") << "h" << endl;

    cout << "Due before 2027-01-01 : ";
    for (const Equipement *equipement : plan.dueBefore("2027-01-01")) {
        cout << equipement->getEquipementId() << " ";
    }
    cout << endl;

    pump.setNextMaintenanceDate("2026-01-01");
    cout << "After date change : ";
    for (const Equipement *equipement : plan.dueBefore("9999-99-99")) {
        cout << equipement->getEquipementId() << " ";
    }
    cout << endl;

    cout << "Remove eqp-0001 : " << plan.removeEquipmentById("eqp-0001") << ", again : "
         << plan.removeEquipmentById("eqp-0001") << endl;
    plan.listEquipments();
    cout << endl;

    MaintenancePlan plein("Plein");
    vector<UncatalogedEquipement> reserve(MaintenancePlan::MAX_EQUIPMENTS + 1);
    for (int i = 0; i <= MaintenancePlan::MAX_EQUIPMENTS; ++i) {
        reserve[i].setEquipementId("eqp-01" + to_string(i));
        cout << plein.addEquipments(&reserve[i]) << " ";
    }
    cout << endl << endl;
    cout << pump.inspect() << " " << compressor.inspect() << endl;

    return 0;
}
