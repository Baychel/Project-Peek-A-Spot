#include <ETH.h>

#define ETH_PHY_TYPE   ETH_PHY_LAN8720
#define ETH_PHY_ADDR   0
#define ETH_PHY_MDC    23
#define ETH_PHY_MDIO   18
#define ETH_PHY_POWER  12
#define ETH_CLK_MODE   ETH_CLOCK_GPIO0_OUT

void setup() {
  Serial.begin(115200);
  delay(2000);

  bool ok = ETH.begin(
    ETH_PHY_TYPE,
    ETH_PHY_ADDR,
    ETH_PHY_MDC,
    ETH_PHY_MDIO,
    ETH_PHY_POWER,
    ETH_CLK_MODE
  );

  delay(3000);

  if (ok) {
    Serial.print("Ethernet MAC: ");
    Serial.println(ETH.macAddress());
  } else {
    Serial.println("ETH.begin failed");
  }
}

void loop() {}