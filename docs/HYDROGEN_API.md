# Hydrogen model API

The hydrogen model retains its detailed research behavior: component degradation,
replacement, minimum-runtime constraints, thermal output, external hydrogen demand,
and curtailed-hydrogen potential are unchanged. The API now also exposes descriptive
names consistent with the other storage models.

Existing abbreviated names remain supported and refer to the same values. This makes
the naming update source- and data-compatible rather than a breaking migration.

| Descriptive name | Backward-compatible name |
| --- | --- |
| `electrolyzer_capacity_kW` | `el_capacity_kW` |
| `electrolyzer_quantity` | `el_quantity` |
| `electrolyzer_specific_consumption_kWh_per_kg` | `el_spec_consumption_kWh` |
| `fuel_cell_capacity_kW` | `fc_capacity_kW` |
| `fuel_cell_quantity` | `fc_quantity` |
| `fuel_cell_specific_consumption_kg_per_kWh` | `fc_spec_consumption_kg` |
| `tank_capacity_kg` | `h2_tank_capacity_kg` |
| `tank_capital_cost_per_kg` | `h2_tank_cost_kg` |
| `hydrogen_energy_content_kWh_per_kg` | `kWh_kg_conversion` |
| `compressor_efficiency` | `n_compressor` |
| `water_demand_L_per_kg` | `water_demand_L` |
| `fuel_cell_efficiency` | `n_fuelcell` |
| `electrolyzer_efficiency` | `n_electrolyzer` |
| `round_trip_efficiency` | `n_h2_overall` |

Generic storage code can use `getAcceptablekW(dt_hrs)`,
`getAvailablekW(dt_hrs)`, `getMinimumChargingPowerkW(dt_hrs)`,
`getMinimumDischargingPowerkW()`, `commitCharge(...)`, and
`commitDischarge(...)`. The original timestep-aware and hydrogen-specific methods
remain available.

Construction now rejects invalid ratios, non-positive physical capacities and
conversion factors, invalid component time-series lengths, and inconsistent external
hydrogen-load data. These checks prevent undefined behavior without changing valid
model calculations.
