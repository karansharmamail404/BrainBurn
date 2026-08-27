# =======================================================
# BRAINBURN: DECIMAL COUNTER (0 to 9)
# Outputs: "0123456789"
# =======================================================

# Setup Cell 0 = -7 (backward jump displacement)
SNUFF 7
BLISTER

# Setup Cell 1 = 48 ('0') and ACC = 10 (loop iterations)
STOKE
IGNITE 6
BLISTER
SMELT 8
BLISTER
IGNITE 4
QUENCH

# Loop: Step to Cell 1, swap digit into ACC, scream, increment digit, swap back,
# decrement counter, step to Cell 0, scorch branch
STOKE
BLISTER
SCREAM
IGNITE
BLISTER
SNUFF
QUENCH
SCORCH
