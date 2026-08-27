# =======================================================
# BRAINBURN: ECHO STREAM
# Echoes characters from stdin until EOF (ACC == 0)
# =======================================================

# Store loop jump offset (-2) in Cell 0
SNUFF 2
BLISTER

# Prime the pump: read first byte into ACC
DEVOUR

# Echo loop:
# Scream current byte, devour next byte, scorch back if ACC != 0
SCREAM
DEVOUR
SCORCH


