/*
 *  PGMcpp : PRIMED Grid Modelling (in C++)
 *
 *  Sophie Janke
 *  email:  sophiejanke@uvic.ca
 *  github: sophiejanke
 *
 *  See license terms
 *
 */


///
/// \file H2.h
///
/// \brief Header file for the H2 class.
///


#ifndef H2_H
#define H2_H


#include "Storage.h"
#include "Electrolyzer.h"
#include "FuelCell.h"

#include "../std_includes.h"
#include "../../third_party/fast-cpp-csv-parser/csv.h"
#include "../Interpolator.h"

#include <iostream>
#include <vector>


///
/// \struct H2Inputs
///
/// \brief A structure which bundles the necessary inputs for the H2 constructor.
///     Provides default values for every necessary input. 
///
///

struct H2Inputs {
    StorageInputs storage_inputs; ///< An encapsulated StorageInputs instance. 
    ElectrolyzerInputs electrolyzer_inputs; ///< An encapsulated ElectrolyzerInputs instance. 
    FuelCellInputs fuelcell_inputs; ///< An encapsulated FuelCellInputs instance.

    std::string path_2_external_hydrogen_load_time_series; ///< A string defining the path to the external hydrogen load csv
    
    double capital_cost = -1; ///< The capital cost of the asset (undefined currency). -1 is a sentinel value, which triggers a generic cost model on construction (in fact, any negative value here will trigger). Note that the generic cost model is in terms of Canadian dollars [CAD].
    double operation_maintenance_cost_kWh = -1; ///< The operation and maintenance cost of the asset [1/kWh] (undefined currency). This is a cost incurred per unit of energy charged/discharged. -1 is a sentinel value, which triggers a generic cost model on construction (in fact, any negative value here will trigger). Note that the generic cost model is in terms of Canadian dollars [CAD/kWh].
    union {
        double generic_operation_maintenance_cost_kWh = 0.06;
        double h2system_operation_maintenance_cost_kWh; ///< Backward-compatible alias.
    };

    double init_SOC = 0.5; ///< The initial state of charge of the asset.
    double min_SOC = 0.01; ///< The minimum state of charge of the asset. Will toggle is_depleted when reached.
    double hysteresis_SOC = 0.1; ///< The state of charge the asset must achieve to toggle is_depleted.
    double max_SOC = 1.0; ///< The maximum state of charge of the asset. 
    double replace_SOH_el = 0.9; ///< The replacement state of health fo the electrolyzer component.
    double replace_SOH_fc = 0.9; ///< The replacement state of health fo the fue cell component.
    double power_degradation_flag = false; ///< A flag which indicates whether or not power degradation should be modelled.

    union { double hydrogen_energy_content_kWh_per_kg = 33.3; double kWh_kg_conversion; };
    union { double fuel_cell_minimum_load_ratio = 0.25; double fc_min_load_ratio; };
    union { double electrolyzer_minimum_load_ratio = 0.1; double el_min_load_ratio; };
    union { double fuel_cell_minimum_runtime_hrs = 0.1; double fc_min_runtime; };
    union { double electrolyzer_minimum_runtime_hrs = 0.1; double el_min_runtime; };
    union { double fuel_cell_ramp_loss = 0.0; double fc_ramp_loss; };
    union { double electrolyzer_ramp_loss = 0.1; double el_ramp_loss; };

    union { double electrolyzer_capacity_kW = 200; double el_capacity_kW; };
    union { double electrolyzer_quantity = 1; double el_quantity; };
    union { double electrolyzer_specific_consumption_kWh_per_kg = 60; double el_spec_consumption_kWh; };
    union { double fuel_cell_capacity_kW = 100; double fc_capacity_kW; };
    union { double fuel_cell_quantity = 1; double fc_quantity; };
    union { double fuel_cell_specific_consumption_kg_per_kWh = 0.055; double fc_spec_consumption_kg; };
    union { double tank_capacity_kg = 200; double h2_tank_capacity_kg; };
    union { double tank_capital_cost_per_kg = 1200; double h2_tank_cost_kg; };
    double compressor_spec_consumption_kWh = 2.5; ///< the specific consumption of the compression system [kWh/kg hydrogen]
    union { double compressor_efficiency = 0.7; double n_compressor; };
    union { double compressor_capital_cost_per_kW = 2700; double compressor_cap_cost_kW; };
    bool compression_included = true; ///< indicator of if we want to include compression in system design or not.
    bool water_treatment_included = true; ///< An indicator whether or not to include water treatment considerations.
    bool external_hydrogen_load_included = false; ///< An indicator whether or not to consider an external hydrogen load.
    bool excess_hydrogen_potential_included = false; ///< An indicator whether or not to consider hydrogen production for curtailment.
    union { double water_treatment_capital_cost_per_kW = 200; double water_treatment_cap_cost; };
    union { double water_demand_L_per_kg = 17.2; double water_demand_L; };

    double cp_air = 1005; ///< constant heat capacity of air [J/kg⋅K]
    double cp_el = 800; ///< constant heat capacity of the electrolyzer [J/kg⋅K]
    double cp_fc = 800; ///< constant heat capacity of the fuel cell [J/kg⋅K]
    double p_el = 2; ///< energy density of the electrolyzer in kg/kW 
    double p_fc = 2; ///< energy density of the electrolyzer in kg/kW 
    double p_air = 1.225; ///< density of air [kg/m^3]
    double v_housing = 15.94; ///< volume of a 10 ft shipping container [m^3]
};

///
/// \class H2
///
/// \brief A derived class of Storage which models energy storage by way of a regenerative green hydrogen cycle. 
///

class H2 : public Storage {
    private:
        //  1. attributes 
        
        //  2. methods - functions
        void __checkInputs(H2Inputs); 
        
        double __getGenericCapitalCost(void); // computes capital cost
        double __getGenericOpMaintCost(void); // computes operation and maintenence cost
        void __toggleDepleted(); // flags asset as depleted
        void __handleDegradation(int,double); // applies degradation modelling and update attributes 
        void __modelDegradation(int,double); // models average energy capacity degradation of full system
        
        void __writeSummary(std::string); 
        void __writeTimeSeries(std::string, std::vector<double>*, int = -1); 
        
        
    public:
        //  1. attributes, a variable belonging to the class, can be accessed from outside the class (because public)
        
        // Add an object for each sub class (el, fc, tank)        
        Electrolyzer electrolyzer;
        FuelCell fuelcell; 

        std::string path_2_external_hydrogen_load_time_series; ///< A string defining the path to the external hydrogen load csv

        union { double generic_operation_maintenance_cost_kWh; double h2system_operation_maintenance_cost_kWh; };

        double dynamic_h2_energy_capacity_kWh; ///< The dynamic (i.e. degrading) energy capacity [kWh] of the asset. 
        double dynamic_h2_power_capacity_kW; ///< The dynamic (i.e. degrading) power capacity [kW] of the asset.
        
        double SOH_el; ///< electrolyzer state of health
        double SOH_fc; ///< fuel cell state of health
        double replace_SOH_el; ///< The replacement state of health fo the electrolyzer component.
        double replace_SOH_fc; ///< The replacement state of health fo the fuel cell component.
        double power_degradation_flag; ///< A flag which indicates whether or not power degradation should be modelled.
        double el_replacements; ///< Number of electrolyzer replacements.
        double fc_replacements; ///< Number of fuel cell replacements.

        union { double electrolyzer_capacity_kW; double el_capacity_kW; };
        union { double electrolyzer_quantity; double el_quantity; };
        union { double electrolyzer_specific_consumption_kWh_per_kg; double el_spec_consumption_kWh; };
        double el_spec_consumption_kWh_initial;
        double el_output_kg;
        union { double fuel_cell_capacity_kW; double fc_capacity_kW; };
        union { double fuel_cell_quantity; double fc_quantity; };
        double fc_output_kW;
        double fc_consumption_kg;
        union { double fuel_cell_specific_consumption_kg_per_kWh; double fc_spec_consumption_kg; };
        double fc_spec_consumption_kg_initial;
        union { double tank_capacity_kg; double h2_tank_capacity_kg; };
        union { double tank_capital_cost_per_kg; double h2_tank_cost_kg; };
        double tank_level_kg; ///< The current amount of hydrogen [kg] in the asset.
        double compressor_spec_consumption_kWh; 
        union { double compressor_efficiency; double n_compressor; };
        union { double compressor_capital_cost_per_kW; double compressor_cap_cost_kW; };
        bool compression_included;
        bool water_treatment_included;
        bool external_hydrogen_load_included;
        bool excess_hydrogen_potential_included;
        union { double water_treatment_capital_cost_per_kW; double water_treatment_cap_cost; };
        union { double water_demand_L_per_kg; double water_demand_L; };

        double total_water_demand_kg; 
        double total_h2_produced_kg;
        double total_el_consumption_kWh;
        double total_curtailed_hydrogen_potential;

        double fc_runtime_hrs;
        double fc_runtime_current_hrs;
        double fc_runtime_hrs_total;
        union { double fuel_cell_minimum_runtime_hrs; double fc_min_runtime; };
        bool fc_is_running;
        bool fc_min_runtime_enforced;
        double fc_runtime_enforced_total;

        double el_runtime_hrs;
        double el_runtime_hrs_total;
        double el_runtime_current_hrs; 
        union { double electrolyzer_minimum_runtime_hrs; double el_min_runtime; };
        bool el_is_running;  
        bool el_min_runtime_enforced;
        double el_runtime_enforced_total;

        bool making_hydrogen_for_external_load; 
        double total_external_hydrogen_load_met;

        double init_SOC; ///< The initial state of charge of the asset. 
        double min_SOC; ///< The minimum state of charge of the asset. Will toggle is_depleted when reached.
        double hysteresis_SOC;; ///< The state of charge the asset must achieve to toggle is_depleted.
        double max_SOC;

        union { double fuel_cell_efficiency; double n_fuelcell; };
        union { double electrolyzer_efficiency; double n_electrolyzer; };
        union { double round_trip_efficiency; double n_h2_overall; };
        union { double hydrogen_energy_content_kWh_per_kg; double kWh_kg_conversion; };
        union { double fuel_cell_minimum_load_ratio; double fc_min_load_ratio; };
        union { double electrolyzer_minimum_load_ratio; double el_min_load_ratio; };
    
        union { double fuel_cell_ramp_loss; double fc_ramp_loss; };
        union { double electrolyzer_ramp_loss; double el_ramp_loss; };

        double cp_air; ///< constant heat capacity of air [kJ/kg⋅K]
        double cp_el; ///< constant heat capacity of the electrolyzer [J/kg⋅K]
        double cp_fc; ///< constant heat capacity of the fuel cell [J/kg⋅K]
        double p_el; ///< energy density of the electrolyzer in kW/kg
        double p_fc; ///< energy density of the electrolyzer in kW/kg        
        double p_air; ///< density of air [kg/m^3]
        double v_housing; ///< volume of a 10 ft shipping container [m^3]
        
        std::vector<double> SOH_el_vec; ///< A vector of the state of health of the electrolyzer
        std::vector<double> SOH_fc_vec; ///< A vector of the state of health of the fuel cell
        std::vector<double> tank_level_vec_kg;
        std::vector<double> hydrogen_load_vec_kg;
        std::vector<double> curtailed_hydrogen_vec_kg; 
        std::vector<double> compression_power_vec_kW;
        std::vector<double> water_demand_vec_kg;
        std::vector<double> n_fuelcell_vec;
        std::vector<double> n_electrolyzer_vec;
        std::vector<double> compression_Q_vec_kW;

        //  2. methods, more functions
        H2(void);
        H2(int, double, H2Inputs); 

        void handleReplacement_el(int); // handle replacement and resetting of H2 system components
        void handleReplacement_fc(int); // handle replacement and resetting of H2 system components

        bool EL_minruntime(int); // helper method to enforce EL minimum runtime constraint
        bool FC_minruntime(int); // helper method to enforce FC minimum runtime constraint

        double getAcceptablekW(int, double) override; // legacy, timestep-aware API
        double getAvailablekW(int, double) override; // legacy, timestep-aware API
        double getAcceptablekW(double) override; // generic Storage-compatible API
        double getAvailablekW(double) override; // generic Storage-compatible API
        double getMinELCapacitykW(double) override; // legacy hydrogen-specific API
        double getMinFCCapacitykW(void) override; // legacy hydrogen-specific API
        double getMinimumChargingPowerkW(double) override;
        double getMinimumDischargingPowerkW(void) override;
        void commitCharge(int, double, double) override;
        double commitDischarge(int, double, double, double) override;
        void commitElectrolysis(int, double, double); // initiate running of el and fill tank 
        double commitFuelCell(int, double, double, double); // initiate running of fc and depleting tank

        double getThermalOutput(int,double); // get thermal energy produced by the electrolyzer, compressor, and fuel cell
        double getMcp(int); // get the total mcp term for the full storage system

        void getExternalHydrogenLoadkg(std::string); // helper method to extract external hydrogen load and store in a vector
        double commitExternalHydrogenLoadkg(int, double); // a helper method to withdraw the external hydrogen load from the hydrogen tank
        void commitCurtailmentHydrogen(int, double, double);
        double getCompressorPowerkW(double); // computes compression energy demand
        void getWaterDemand(int, double); // computes water demand

        ~H2(void);
        
};  /* H2 */


#endif  /* H2_H */
