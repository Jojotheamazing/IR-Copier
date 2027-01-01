# IR-Copier
Copies IR signals (38khz) and mimics it. Uses an esp32 c3 mini for compact size. 

This project features:  
An esp32 c3 mini as the core proccessor  
5 smd programmable buttons  
IR Receiver to copy the signal  
IR Transmitter to mimic the copied signal  
A blue led inducator

# **BOM**
| Item | Quantity | Price | Supplier/Link | Description/Notes | Actual Cost (based on quantity used) |
|---|---|---|---|---|---|
|ESP32-C3 SuperMini| 1 | €4.42 | [AliExpress](https://www.aliexpress.com/item/1005012143614522.html?spm=a2g0o.productlist.main.1.29d611cbhc0cXT&algo_pvid=c173c00d-f28e-485b-a8a9-a979e6a10e18&algo_exp_id=c173c00d-f28e-485b-a8a9-a979e6a10e18-0&pdp_ext_f=%7B%22order%22%3A%223870%22%2C%22spu_best_type%22%3A%22price%22%2C%22eval%22%3A%221%22%2C%22fromPage%22%3A%22search%22%7D&pdp_npi=6%40z%21R%214.41%214.42%21%21%2130.80%2130.81%21%40210398e917984886192151851e0ff7%2112000057621242992%21sea%21GR%213175770038%21X%211%210%21n_tag%3A-29919%3Bd%3A6db62c4c%3Bm03_new_user%3A-29895&curPageLogUid=7mYJG1yWCkkG&utparam-url=scene%3Asearch%7Cquery_from%3A%7Cx_object_id%3A1005012143614522%7C_p_origin_prod%3A)|Main proccesor|€4.42|
|IR Infrared Transmitter Module Ir Digital 38khz Infrared Receiver Sensor| 1 set | €2.33 | [AliExpress](https://www.aliexpress.com/item/1005008230429165.html?spm=a2g0o.productlist.main.20.79c2c7e8W5YK6o&aem_p4p_detail=202612281212493017335046161080003289196&algo_pvid=c491168d-3f17-483f-a4f7-0bfebac3d406&algo_exp_id=c491168d-3f17-483f-a4f7-0bfebac3d406-19&pdp_ext_f=%7B%22order%22%3A%221116%22%2C%22spu_best_type%22%3A%22price%22%2C%22eval%22%3A%221%22%2C%22fromPage%22%3A%22search%22%7D&pdp_npi=6%40z%21R%211.53%211.53%21%21%2110.66%2110.66%21%400b88ab7917984887696615807e0e26%2112000044311523974%21sea%21GR%213175770038%21X%211%210%21n_tag%3A-29919%3Bd%3A6db62c4c%3Bm03_new_user%3A-29895&curPageLogUid=0RmVCO9JhcxU&utparam-url=scene%3Asearch%7Cquery_from%3A%7Cx_object_id%3A1005008230429165%7C_p_origin_prod%3A&search_p4p_id=202612281212493017335046161080003289196_5)|IR receiver and transmiter make sure to buy the SET option|€2.33|
|Perfboard 3x7 cm| 1 | €4.67 | [AliExpress](https://www.aliexpress.com/item/1005011656836863.html?spm=a2g0o.productlist.main.3.69f438b0kdihO5&algo_pvid=4aa28cbd-5897-411c-b431-c6f86038c4b0&algo_exp_id=4aa28cbd-5897-411c-b431-c6f86038c4b0-2&pdp_ext_f=%7B%22order%22%3A%22271%22%2C%22eval%22%3A%221%22%2C%22fromPage%22%3A%22search%22%7D&pdp_npi=6%40z%21R%213.96%214.04%21%21%2127.30%2127.84%21%400b8848bf17988073158411724e0f89%2112000056165903234%21sea%21GR%213175770038%21X%211%210%21n_tag%3A-29919%3Bpre%3A5000000224241915%3Bd%3A6db62c4c%3Bm03_new_user%3A-29895&curPageLogUid=lelzw1qAfByU&utparam-url=scene%3Asearch%7Cquery_from%3A%7Cx_object_id%3A1005011656836863%7C_p_origin_prod%3A) | Any perfboard will work but this is the one i used getting a different will require either modifying the model or drilling holes actuall required size is 3x4 cm (after cutting)| €0.9|
|LED| 1 | ~ | ~ | Optional, any color led works. NEEDS A 220-470 ohm resistor | ~ |
|220-470 ohm resistor| 1 | ~ | ~ | Needed if you want an indicator LED | ~ |
|20PCS 3x6x5mm wihte SMD Tactile Tact Push Button Switch 2Pin| 5 | €7 | [AliExpress](https://www.aliexpress.com/item/1005006195794036.html?spm=a2g0o.productlist.main.28.34db5472oBjLp3&aem_p4p_detail=2026122812170412471697524408320003415025&algo_pvid=ac52ca8d-e6e4-4068-8de5-5b3792e04a31&algo_exp_id=ac52ca8d-e6e4-4068-8de5-5b3792e04a31-27&pdp_ext_f=%7B%22order%22%3A%2286%22%2C%22eval%22%3A%221%22%2C%22fromPage%22%3A%22search%22%7D&pdp_npi=6%40z%21R%211.14%211.14%21%21%217.96%217.96%21%4021038a9c17984890246787375e10c5%2112000036220001851%21sea%21GR%213175770038%21X%211%210%21n_tag%3A-29919%3Bd%3A6db62c4c%3Bm03_new_user%3A-29895&curPageLogUid=XAl9xr9AKjOQ&utparam-url=scene%3Asearch%7Cquery_from%3A%7Cx_object_id%3A1005006195794036%7C_p_origin_prod%3A&search_p4p_id=2026122812170412471697524408320003415025_8)| Make sure to choose 3x6x5mm white option if you dont want to modify the 3d model otherwise any push button works (Price includes shipping i advise to search for local supply)| €2.15|
|Hex Hexagon Socket Button Head Screw Kit M2| 2 | €7.91 | [AliExpress](https://www.aliexpress.com/item/1005007278965396.html?spm=a2g0o.order_list.order_list_main.15.3e801802vyEAxL) | This is a pack of 482 pieces you only need 2 11-14mm lengt| ~ |
|3d printing fillament any kind| 10gr | €10/spool|~| Use any filament you own or make an enclosure from cardboard!!| €0.1|

**You will also need cable anything above 30awg works (I personally advise using 30 awg)**

# **Schematic (pdf in files)**
<img width="1087" height="871" alt="image" src="https://github.com/user-attachments/assets/70bde6f4-2689-4201-bfa3-55c8f9d80424" />





Public onshape document: https://cad.onshape.com/documents/f4146ad28c01175811564238/w/35153bbfae718c048b7932c4/e/e753ca2bba9997dac37e4016

# Instalation guide
1) Plug you esp32 c3 mini to your computer.
2) !Some esp32 c3 boards require to hold the boot button while powering it to enable them and upload the code!
3) Open arduino IDE choose the correct COM port and board
4) Instal the IRRemote library by shirridd. z3t0, ArminJo
5) Hit upload!
Done!!

# How to use:
1) Plug the usb to power the device
2) Hold the button you want to program for 3 seconds until the blue light starts flashing
3) Point the wanted IR signal to the device it should pick it up and stop flashing
4) Give it a try!! Press the now programmed button and the transmiter mimics the signal!!

The device holds memory so no need to re-program the buttons after disconecting and reconecting the device from power

Note: While most devices use 38khz frequency (including led strips, TVs, fans, air conditions, etc) many other electronics are out of reach and require different hardware.

# Final product

<img width="640" height="480" alt="image0 (11)" src="https://github.com/user-attachments/assets/59d742a5-e251-4eb7-8c26-a4d7e5220112" /><img width="640" height="480" alt="image1 (5)" src="https://github.com/user-attachments/assets/3363db88-a4a4-4194-a2b9-e056ec71ac03" />


<img width="480" height="640" alt="image3 (1)" src="https://github.com/user-attachments/assets/9f9f2211-f218-4630-baff-965ce35ae643" />
<img width="480" height="640" alt="image0 (10)" src="https://github.com/user-attachments/assets/a0cd0a73-2db9-4643-9fcd-b5467000943f" />
<img width="480" height="640" alt="image2 (1)" src="https://github.com/user-attachments/assets/844da2ec-0d0b-45dd-a3bb-b008826c5910" />
<img width="480" height="640" alt="image1 (4)" src="https://github.com/user-attachments/assets/428e647a-25a8-4202-8f46-6d2c6bec37d3" />


https://youtube.com/shorts/Q_KdlMWDKxA
https://github.com/user-attachments/assets/eda4294b-b473-4a41-840b-4680e66c7d4c



# **⚠️IMPORTANT⚠️:**  
For educational purpose only.  
Please ensure this device is used strictly in accordance with local laws and regulations.   
Any unlawful use isn't my responsibility. 

All files to recreate the project are in this repo.
