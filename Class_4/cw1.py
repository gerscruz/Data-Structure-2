from collections import Counter

def scramble(s1, s2):
    count1 = Counter(s1)
    count2 = Counter(s2)

    for ch, needed in count1.items():
        if count2[ch] < needed:
            return False
    return True
