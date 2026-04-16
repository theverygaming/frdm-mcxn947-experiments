- MCU datasheet: https://www.nxp.com/docs/en/data-sheet/MCXNP184M150F70.pdf
- How to program: https://www.nxp.jp/docs/en/application-note/AN14460.pdf
- MCU reference manual: https://www.nxp.com/webapp/Download?colCode=MCXNP184M150F70RM

- the MCU on the `FRDM-MCXN947` seems to be specifically the `MCXN947VDFT` 

1. connect to the board via the HS-USB port (J11)
2. hold down RESET button, hold down ISP, release RESET, release ISP

   now the USB device `ID 1fc9:014f NXP Semiconductors USB COMPOSITE DEVICE` should show up
3. dumping factory firmware
   `sudo blhost -u 0x1FC9,0x014F -j -- read-memory 0x0 2000000 dump.bin`
4. disassembling factory firmware
   `arm-none-eabi-objdump -D -b binary -m arm -M force-thumb --adjust-vma=0x08000000 --start-address=0x080002b0 fw-2026-04-14T22\:50.bin > fw.txt`

...

How to flash:
1. erase `sudo blhost -u 0x1FC9,0x014F -j -- flash-erase-all`
2. flash `sudo blhost -u 0x1FC9,0x014F -j -- write-memory 0x0 out.bin`

Debugging:
1. `sudo openocd -f openocd_frdm-mcxn947.cfg`
2. `arm-none-eabi-gdb --eval-command="target extended-remote localhost:3333"`
3. `monitor reset halt` might work:tm:
