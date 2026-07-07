slots: int = 10 #Amount of slots

hash_table = [] #Define as a list

def init():
    for i in range(slots):
        hash_table.append([])

def hash_function_module(key: int) -> int:
    return key % slots

def hash_function_midsquare(key: int) -> str:
    #Pass to string and slice into integer
    remove_ = 1
    key = str(key ** 2)
    slot = slot[remove_:remove_]
    return slot

def hash_function_truncate(key: int) -> int:
    #Stablis the differetes spots to allocate
    positions = (3, 4, 8)
    key_str = str(key)
    slot = ''
    for p in positions:
        slot += key_str[p]
    return slot

def insert(key: int): 
    slot = hash_function_module(key)
    if slot not in hash_table:
        hash_table[slot] = []
    hash_table[slot].append(key)

def search(key: int) -> int:
    slot = hash_function_module(key)
    value = -1

    for i, key_i in enumerate(hash_table[slot]):
        if key_i == key:
            value = slot, i
    return value
    