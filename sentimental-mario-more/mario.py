from cs50 import get_int

# Prompt the user for the half-pyramid's height
height = get_int("Height: ")

# If the user fails to provide a good height, re-prompt again
while not (0 < height and height < 9):
    height = get_int("Height: ")

# Print the half-pyramid
blocks = "#  #"
gaps = height - 1
for i in range(height):
    print(" " * gaps + blocks)
    blocks = "#" + blocks + "#"
    gaps -= 1
