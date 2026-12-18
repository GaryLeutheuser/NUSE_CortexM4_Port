set mem inaccessible-by-default off

define reflash
  make
  set confirm off
  file build/startup.elf
  directory
  set confirm on
  monitor reset halt
  load
  monitor reset halt
end