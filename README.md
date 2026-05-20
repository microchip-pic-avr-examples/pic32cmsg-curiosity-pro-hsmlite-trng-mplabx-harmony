<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Random Key Generation using the HSM-Lite's True Random Number Generator (TRNG)

This example project uses the PIC32CM SG Curiosity Pro development kit to the capabilities of the built-in True Random Number Generator (TRNG) of the Hardware Security Module-Lite (HSM-Lite) peripheral on the PIC32CM SG devices — based on the Arm® Cortex®-M23 processor. This application uses Arm® TrustZone® technology to secure interactions between sensitive data and non-secure interfaces. The demonstration shows the generation of different types of cryptographic keys from the TRNG.

## Related Documentation
- [PIC32CM SG00 Product Page](https://www.microchip.com/en-us/products/microcontrollers/32-bit-mcus/pic32-sam/pic32cm-sg?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony-github&utm_bu=MCU08)
- [HSM-Lite Driver API Reference Documentation](https://onlinedocs.microchip.com/oxy/GUID-3A995555-F08D-4E84-825E-217FB1E1009F-en-US-6/index.html?contextId=CAM)
- [PIC32CM SG00/GC00 Family Data Sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU32/ProductDocuments/DataSheets/PIC32CM-SG00-Family-Data-Sheet-DS60001921.pdf)
- [TrustZone for Cortex-M Documentation](https://developer.arm.com/documentation/100690/latest/)
  
## Software Used
- [MPLAB® X IDE v6.30](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony-github&utm_bu=MCU08)
- [MPLAB® XC32 v5.00](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc32?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony-github&utm_bu=MCU08)
- [MCC® Harmony v3](https://www.microchip.com/en-us/tools-resources/configure/mplab-harmony?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony-github&utm_bu=MCU08)
- [MPLAB® Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony-github&utm_bu=MCU08)


## Hardware Used
- [PIC32CM SG Curiosity Pro Development Kit](https://www.microchip.com/en-us/development-tool/ev53v42a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-SG00&utm_content=pic32cmsg-curiosity-pro-hsmlite-trng-mplabx-harmony-github&utm_bu=MCU08)  
![PIC32CM SG Curiosity Pro Development Kit](images/pic32cmsg-cpro.png)

## Operation
### What Is a True Random Number Generator?
A True Random Number Generator (TRNG) produces unpredictable, high-quality random numbers by leveraging physical entropy sources within the hardware. Unlike pseudo-random number generators that use algorithms, TRNGs generate truly random data that cannot be reproduced or predicted. This randomness is essential for generating cryptographic keys, initialization vectors, nonces, and other security parameters.

### What Is the HSM-Lite?
The Hardware Security Module Lite (HSM-Lite) peripheral integrates high-performance cryptographic accelerators, a True Random Number Generator (TRNG), and scatter-gather DMA into a single module. The AHB Host port is used for high bandwidth access to system memory for encryption, hashing, and public key operations.

In devices with TrustZone, the HSM-Lite is typically configured to be a secure peripheral, restricting access for the HSM-Lite registers to the secure world only. Secure world firmware provides cryptographic services to the non-secure world using an API. The HSM-Lite has the capability to act as a non-secure Host for these operations.

### What Is Arm® TrustZone?
TrustZone is a security feature available to some Arm Cortex-M products that enables users to protect not just sensitive data but also the code running inside the device. Critical security firmware, assets, and information can be isolated from the rest of the application. TrustZone enables the division of an application into a Secure zone and Non-Secure zone, with a secure gateway serving as an interface between the two zones. In this application, the code to run the HSM-lite accelerators is in the Secure Zone, with the rest of the application in the Non-Secure zone, as shown in the following figure.

 **Figure 1.** TrustZone® Setup  
![figure3](images/trustzone.png)

### Demo Overview
- **Step 1: Generate AES-256 Symmetric Key:** Creates a 256-bit random key suitable for AES encryption operations

 **Figure 2.** 256-bit AES Key Generation  
    ![Step 1 - TRNG](images/step_1.png)

- **Step 2: Generate 128-bit Initialization Vector (IV):** Creates a 128-bit random IV for use in AES encryption modes like GCM

 **Figure 3.** 128-bit Initialization Vector Generation  
    ![Step 2 - TRNG](images/step_2.png)

## Opening Projects in MPLAB® X IDE
1. Clone or download this project from GitHub® to the local machine.
2. If downloaded as a `.zip` file, extract the files to a location preferably as close as possible to the root directory (for example, C:/) before going to the next step.
3. In MPLAB X IDE, go to _File>Open Project_. Navigate to the location where the project was extracted and select the `trng.X` project under the `hsmlite04777-driver-trng-demo` folder. Click the **Open Project** button to open the project.
    
**Figure 4.** Opening the Project in MPLAB® X IDE  
![figure4](images/fig5.png)

## Running the Example Project in MPLAB® X IDE
1. Connect the Debug USB port of the PIC32CM SG00 Curiosity Pro evaluation kit to the PC using the Micro-USB to USB 2.0 cable.
2. Under the Projects window, right-click the `trng` project name. 
3. In the menu, select Make and Program Device.
4. Under the **Output** tab, wait for the programming to complete.
5. To view the output, launch the MPLAB Data Visualizer by clicking the icon on the toolbar.
6. In MPLAB Data Visualizer, find the Serial COM port for the PICkit™ 4 on board of the PIC32CM SG Curiosity Pro kit. Click the **Display as text in the terminal** button to view the terminal output. 
   
**Figure 5.** Location of Display as Text Button  
![Display as text button](images/DisplayTerminal.png)

7. Press the **RESET** button on the PIC32CM SG00 Curiosity Pro board and the output will be visible in the MPLAB Data Visualizer terminal. 

**Figure 6.** Demo Output  
![output](images/output.png)

## Importing and Running the Project in Visual Studio Code® (VS Code®)
1. In VS Code, go to *File>Open Folder*. Navigate to the location where the project was extracted and open the `hsmlite04777-driver-trng-demo` folder. Click the **Select Folder** button to open the project. The MPLAB Extension will automatically detect it as an MPLAB project. A pop-up window will appear to ask if you want to import the project. Click **Yes** to import the project.  
>**Note:** VS Code will try to open the other folders in the workspace. It is safe to ignore these prompts.
2. Build the project by pressing CTRL + Shift + P and typing `MPLAB CMake: Clean and Build` in the VS Code Command Palette. Select the default configuration for `trng.X`.
3. Run the project by pressing CTRL + Shift + P and typing `MPLAB: Program Device` in the VS Code Command Palette. Select the default configuration for `trng.X`.
4. Verify that the programming has completed.

**Figure 7.** Program Complete  
![Program Complete](images/ProgramRunning.png)

5. To view the output, launch the MPLAB Data Visualizer by pressing CTRL + Shift + P and typing `MPLAB: Data Visualizer` in the VS Code Command Palette.
6. In the MPLAB Data Visualizer, find the Serial COM port for the PICkit™ 4 on board the PIC32CM SG Curiosity Pro kit. Click the **Display as text in the terminal** button to view the terminal output. 
7. Press the **RESET** button on the PIC32CM SG Curiosity Pro board and the output will be visible in the MPLAB Data Visualizer terminal. 

**Figure 8.** Demo Output on VS Code®  
![output](images/outputvscode.png)

## Conclusion
 The project demonstrates how to use the PIC32CM SG Curiosity Pro kit and HSM-Lite’s True Random Number Generator to securely generate cryptographic keys, leveraging TrustZone for separation of secure and non-secure operations. Comprehensive setup steps and clear device documentation are provided, ensuring reproducible results and easy adoption for embedded cryptography tasks.

## Related Projects
For more ways to use the HSM Lite, check out the other example projects:
- [Single- and Multi-step Digest Computation using the HSM-Lite Hash Accelerator](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-hash-mplabx-harmony.git) 
- [Digital Signature Generation and Verification using the HSM-Lite PKE Accelerator](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-pke-mplabx-harmony.git)
- [Single- and Multi-step Symmetric Encryption using the HSM-Lite AES Accelerator](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-aes-mplabx-harmony.git)
- [Secure Message Transmission using HSM-Lite](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-hsmlite-securemsg-mplabx-harmony.git)

For other security peripherals, check out the Physically Unclonable Function (PUF) peripheral examples:
- [Using the Physically Unclonable Function (PUF) Peripheral for Cryptography Operations](https://github.com/microchip-pic-avr-examples/pic32cmsg-curiosity-pro-puf-demo-mplabx-harmony.git)