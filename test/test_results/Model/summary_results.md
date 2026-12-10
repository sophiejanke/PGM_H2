# Model Summary Results

--------

## Electrical Load

Path: data/test/electrical_load/electrical_load_generic_peak-500kW_1yr_dt-1hr.csv  
Data Points: 8760  
Years: 0.999886  
Min: 82.1211 kW  
Mean: 258.373 kW  
Max: 500 kW  

--------

## Controller

Control Mode: LOAD_FOLLOWING  
Firm Dispatch Ratio: 0.1  
Load Reserve Ratio: 0.1  

--------

## 1D Renewable Resources

Resource Key: 0  
Type: SOLAR  
Path: data/test/resources/solar_GHI_peak-1kWm2_1yr_dt-1hr.csv  

Resource Key: 1  
Type: TIDAL  
Path: data/test/resources/tidal_speed_peak-3ms_1yr_dt-1hr.csv  

Resource Key: 3  
Type: WIND  
Path: data/test/resources/wind_speed_peak-25ms_1yr_dt-1hr.csv  

Resource Key: 4  
Type: HYDRO  
Path: data/test/resources/hydro_inflow_peak-20000m3hr_1yr_dt-1hr.csv  


--------

## 2D Renewable Resources

Resource Key: 2  
Type: WAVE  
Path: data/test/resources/waves_H_s_peak-8m_T_e_peak-15s_1yr_dt-1hr.csv  


--------

## Combustion Assets

Asset Index: 0  
Type: DIESEL  
Capacity: 100 kW  

Asset Index: 1  
Type: DIESEL  
Capacity: 150 kW  

Asset Index: 2  
Type: DIESEL  
Capacity: 250 kW  

Asset Index: 3  
Type: DIESEL  
Capacity: 100 kW  

Asset Index: 4  
Type: DIESEL  
Capacity: 100 kW  


--------

## Noncombustion Assets

Asset Index: 0  
Type: HYDRO  
Capacity: 300 kW  
Reservoir Capacity: 100000 m3  


--------

## Renewable Assets

Asset Index: 0  
Type: SOLAR  
Capacity: 100 kW  
Firmness Factor: 0.2  

Asset Index: 1  
Type: SOLAR  
Capacity: 100 kW  
Firmness Factor: 0.2  

Asset Index: 2  
Type: TIDAL  
Capacity: 100 kW  
Firmness Factor: 0.8  

Asset Index: 3  
Type: WAVE  
Capacity: 100 kW  
Firmness Factor: 0.8  

Asset Index: 4  
Type: WIND  
Capacity: 100 kW  
Firmness Factor: 0.5  


--------

## Storage Assets

Asset Index: 0  
Type: LIION  
Power Capacity: 100 kW  
Energy Capacity: 1000 kWh  


--------

## Results

Net Present Cost: 3.34626e+06  

Total Noncombustion and Renewable Dispatch: 2.25776e+06 kWh  
Total Combustion Dispatch: 3791.83 kWh  
Total Dispatch: 2.26155e+06 kWh  

Total Noncombustion and Renewable Charge: 8188.03 kWh  
Total Combustion Charge: 0 kWh  
Total Discharge: 1803.06 kWh  

Renewable Penetration: 0.998325  

Levellized Cost of Energy: 1.52024 per kWh dispatched/discharged  

Total Fuel Consumed: 2981.7 L (Annual Average: 2982.04 L/yr)  

Storage [kWh] vs. Renewable Generation [kW]: 2
Effective Load Carrying Capability (ELCC): 0.000798608

Total Carbon Dioxide (CO2) Emissions: 8050.58 kg (Annual Average: 8051.5 kg/yr)  
Total Carbon Monoxide (CO) Emissions: 53.0742 kg (Annual Average: 53.0803 kg/yr)  
Total Nitrogen Oxides (NOx) Emissions: 4.17438 kg (Annual Average: 4.17485 kg/yr)  
Total Sulfur Oxides (SOx) Emissions: 12.5231 kg (Annual Average: 12.5246 kg/yr)  
Total Methane (CH4) Emissions: 2.08719 kg (Annual Average: 2.08743 kg/yr)  
Total Particulate Matter (PM) Emissions: 0.29817 kg (Annual Average: 0.298204 kg/yr)  

--------

