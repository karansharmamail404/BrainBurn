# =======================================================
# BRAINBURN: ARITHMETIC FUSION
# Computes: 3 + 5 = 8
# Outputs: "8\n"
# =======================================================

# Generate base 48 ('0') in Cell 0
IGNITE 6
BLISTER
SMELT 8
BLISTER
SNUFF 6

# Store 3 in Cell 1
STOKE
IGNITE 3
BLISTER

# Store 5 in Cell 2
STOKE
IGNITE 5
BLISTER

# Return to Cell 0, fuse Cell 0 (48), Cell 1 (3), and Cell 2 (5) into ACC (56 = '8')
QUENCH 2
SMELT
STOKE
SMELT
STOKE
SMELT

# Scream the result ('8')
SCREAM

# Cool down by 46 to reach 10 ('\n') and scream newline
SNUFF 46
SCREAM
