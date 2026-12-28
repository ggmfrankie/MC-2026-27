define reload
  monitor reset halt
  load
  monitor reset halt
end

set output-radix 16

target extended-remote localhost:3333
monitor reset halt
file build/boot.elf
load
monitor reset halt

