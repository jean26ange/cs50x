from cs50 import get_string
from re import findall

# Ask the user to type in some text
text = get_string("Text: ")

# Words
W = findall(r"\b\w+(?:[-']\w+)*\b", text)
W = len(W)

# Letters
L = sum(_.isalpha() for _ in text)
L = (L / W) * 100

# Sentences
S = findall(r"[.!?]+", text)
S = len(S)
S = (S / W) * 100

# Grade level
level = round(0.0588 * L - 0.296 * S - 15.8)

# Output the grade level for the text
if level < 1:
    print("Before Grade 1")
elif level < 16:
    print(f"Grade {level}")
else:
    print("Grade 16+")
