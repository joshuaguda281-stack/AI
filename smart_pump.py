soil_dry = True
water_available = True
system_enabled = True

pump_on = soil_dry and water_available and system_enabled

if pump_on:
    print("Pump ON")
else:
    print("Pump OFF")