#include <Adafruit_TinyUSB.h>
#include <bluefruit.h>
#include <MIDI.h>

#include <Arduino.h>
#ifdef SOFTDEVICE_PRESENT
  #include <nrf_sdm.h>
#endif


const int PIN_PREV = 12;
const int PIN_NEXT = 20;
bool midiMode = true;

bool lastPrevPressed = false;
bool lastNextPressed = false;

BLEDis bledis;
BLEHidAdafruit blehid;
BLEMidi blemidi;

MIDI_CREATE_INSTANCE(BLEMidi, blemidi, MIDI);

void setup()
{
    Serial.begin(115200);
    pinMode(PIN_PREV, INPUT_PULLUP);
    pinMode(PIN_NEXT, INPUT_PULLUP);

    

    // for (int i = 1; i <= 20; i++)
    // {
    //     pinMode(i, INPUT_PULLUP);
    // }


    Serial.println("starting up");

    // Bluefruit.configPrphBandwidth(BANDWIDTH_MAX);
    // Bluefruit.begin();
    // Bluefruit.setTxPower(4);
    // Bluefruit.setName("foot pedal thing");

    // // request connection interval between 7.5 and 15ms for low latency
    // Bluefruit.Periph.setConnInterval(6, 12);
    // Bluefruit.Periph.setConnectCallback(connect_callback);
    // Bluefruit.Periph.setDisconnectCallback(disconnect_callback);

    // // device information service
    // bledis.setManufacturer("audio");
    // bledis.setModel("nrf52840");
    // bledis.begin();

    // blehid.begin();

    // // MIDI.begin(MIDI_CHANNEL_OMNI);
    // startAdvertising();
    // Serial.println("strarted");
}

void startAdvertising()
{
    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addTxPower();
    Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);

    Bluefruit.Advertising.addService(blehid);
    // Bluefruit.Advertising.addService(blemidi);

    Bluefruit.ScanResponse.addName();
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setInterval(32, 244); // pretty fast advertising interval
    Bluefruit.Advertising.start(0);
}

// this runs when something connects
void connect_callback(uint16_t conn_handle)
{
    BLEConnection *conn = Bluefruit.Connection(conn_handle);

    // request the fast interval
    conn->requestConnectionParameter(6, 12);
    // apparently this can make it faster on modern macos
    conn->requestPHY();

    Serial.println("we conected to something");
}

void disconnect_callback(uint16_t conn_handle, uint8_t reason)
{
    (void)conn_handle;
    (void)reason;
    Serial.println("goodbye");
}

void loop()
{
    delay(5);
    // check buttons and things
    bool prevPressed = !digitalRead(PIN_PREV);
    bool nextPressed = !digitalRead(PIN_NEXT);

    // for (int i = 1; i <= 20; i++)
    // {
    //     if (!digitalRead(i))
    //     {
    //         Serial.print("button ");
    //         Serial.print(i);
    //         Serial.println(" pressed");
    //     }
    // }

    Serial.print("prev: ");
    Serial.print(prevPressed);
    Serial.print(" next: ");
    Serial.println(nextPressed);

}

//puts it in deep sleep, this is just here so i dont have to desolder the battery for now


bool isUsbConnected() {
  return (NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk) != 0;
}

void enterDeepSleep() {
  // dont let it do it if usb is conencted
  if (isUsbConnected()) {
    return;
  }

  delay(100); 

#ifdef SOFTDEVICE_PRESENT
  uint8_t sd_en = 0;
  (void)sd_softdevice_is_enabled(&sd_en);
  if (sd_en) {
    sd_power_system_off();
  }
#endif

  // usb will wake it up again
  NRF_POWER->SYSTEMOFF = 1;
}

void setup() {
  Serial.begin(115200);
  
  
  uint32_t resetReason = NRF_POWER->RESETREAS;
  NRF_POWER->RESETREAS = 0xFFFFFFFF; // clear flags for next boot

  if (resetReason & POWER_RESETREAS_VBUS_Msk) {
    //the usb woke it up
  }
}


