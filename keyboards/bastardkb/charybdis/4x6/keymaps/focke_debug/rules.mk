VIA_ENABLE = yes
TAP_DANCE_ENABLE = yes
COMBO_ENABLE = yes
DYNAMIC_TAPPING_TERM_ENABLE = yes

CONSOLE_ENABLE = yes
DEBOUNCE_TYPE = custom
SRC += debounce.c

SRC+=tap_dance.c
VPATH += src
INCLUDE_PATHS += src
INC += src
