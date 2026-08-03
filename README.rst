Overview
********

This will build a Zephyr image that turns an Seeed Xiao esp32c6 board (and perhaps other RISC-V based esp32 modules) into an OpenThread router. It assumes that there will be an external antenna connected to the board.

Building
********

Build the image like this::

  west build -p always -b esp32c6_devkitc/esp32c6/hpcore . -- -DSNIPPET="espressif-flash-4M"


Configuring to join your mesh
=============================

Go the command line prompt on your border router and run::

  sudo ot-ctl dataset active -x

Paste the output of the previous command into this command run from the shell on your Seeed Xiao that's running the image from this repository::

  ot dataset set active <output from -x command>
  ot ifconfig up
  ot thread start
