# =======================================================
# BRAINBURN CHALLENGE: THE ESOTERIC TRUTH MACHINE
# Reads '0' or '1' from stdin:
# - If '0': emits '0' and halts cleanly.
# - If '1': loops infinitely screaming '1'.
# =======================================================

# Cell 0: loop offset (-1)
SNUFF
BLISTER

# Cell 2: forward jump offset to '1' branch (+7)
STOKE 2
IGNITE 7
BLISTER

# Cell 3: forward jump offset to exit (+10)
STOKE
IGNITE 10
BLISTER

# Return to Cell 0, step to Cell 1, and devour input character
QUENCH 3
STOKE
DEVOUR
BLISTER

# Compute ACC = input - 48 (0 for '0', 1 for '1')
SMELT
SNUFF 48

# Check branch: if input != 0, scorch to '1' branch
STOKE
SCORCH

# Branch '0': emit '0' and scorch past end of program
QUENCH
SMELT
SCREAM
STOKE 2
SCORCH

# Branch '1': emit '1' and loop forever
QUENCH
SNUFF
SMELT
QUENCH
SCREAM
SCORCH
