from typing import Optional, Tuple, List

# ============================================
# CONFIGURACIÓN
# ============================================

slots: int = 10  # Cantidad de slots
hash_table: List[List[int]] = []  # Tabla hash como lista de listas

# ============================================
# INICIALIZACIÓN
# ============================================

def init():
    """Inicializa la tabla hash con listas vacías"""
    global hash_table
    hash_table = [[] for _ in range(slots)]
    print(f"✅ Tabla hash inicializada con {slots} slots")

# ============================================
# FUNCIONES HASH
# ============================================

def hash_function_module(key: int) -> int:
    """Función hash por módulo (la más común y simple)"""
    return key % slots

def hash_function_midsquare(key: int) -> int:
    """
    Método del cuadrado medio:
    1. Eleva al cuadrado
    2. Toma 2 dígitos del centro
    3. Aplica módulo para estar en rango
    """
    cuadrado = str(key ** 2)
    
    # Si es muy corto, usar módulo
    if len(cuadrado) < 3:
        return key % slots
    
    # Tomar 2 dígitos del centro
    medio = len(cuadrado) // 2
    slot_str = cuadrado[medio-1:medio+1]
    slot = int(slot_str)
    
    return slot % slots

def hash_function_truncate(key: int) -> int:
    """
    Método de truncamiento:
    Toma dígitos en posiciones específicas (3, 4, 8)
    """
    positions = (3, 4, 8)
    key_str = str(key)
    
    # Verificar que la clave tenga suficientes dígitos
    if len(key_str) <= max(positions):
        return key % slots  # Fallback a módulo
    
    # Construir slot con dígitos seleccionados
    slot_str = ''
    for p in positions:
        slot_str += key_str[p]
    
    return int(slot_str) % slots if slot_str else key % slots

# ============================================
# OPERACIONES PRINCIPALES
# ============================================

def insert(key: int, hash_func=hash_function_module):
    """
    Inserta una clave en la tabla hash
    
    Args:
        key: Clave a insertar
        hash_func: Función hash a usar (por defecto módulo)
    """
    slot = hash_func(key)
    hash_table[slot].append(key)
    print(f"✅ Insertado {key} en slot {slot}")

def search(key: int, hash_func=hash_function_module) -> Optional[Tuple[int, int]]:
    """
    Busca una clave en la tabla hash
    
    Returns:
        Tuple (slot, índice) si encuentra, None si no
    """
    slot = hash_func(key)
    
    for i, key_i in enumerate(hash_table[slot]):
        if key_i == key:
            return (slot, i)  # Encontrado
    
    return None  # No encontrado

def search_simple(key: int, hash_func=hash_function_module) -> int:
    """
    Versión simple: retorna el slot o -1
    """
    slot = hash_func(key)
    
    if key in hash_table[slot]:
        return slot
    return -1

def delete(key: int, hash_func=hash_function_module) -> bool:
    """
    Elimina la PRIMERA ocurrencia de la clave
    """
    slot = hash_func(key)
    
    for i, key_i in enumerate(hash_table[slot]):
        if key_i == key:
            del hash_table[slot][i]
            print(f"🗑️ Eliminado {key} del slot {slot}")
            return True
    
    print(f"❌ {key} no encontrado")
    return False

def delete_all(key: int, hash_func=hash_function_module) -> int:
    """
    Elimina TODAS las ocurrencias de la clave
    Returns: Número de elementos eliminados
    """
    slot = hash_func(key)
    eliminados = 0
    
    # Eliminar en reversa para no afectar índices
    for i in range(len(hash_table[slot]) - 1, -1, -1):
        if hash_table[slot][i] == key:
            del hash_table[slot][i]
            eliminados += 1
    
    if eliminados > 0:
        print(f"🗑️ Eliminados {eliminados} elementos {key} del slot {slot}")
    else:
        print(f"❌ {key} no encontrado")
    
    return eliminados

# ============================================
# FUNCIONES DE VISUALIZACIÓN
# ============================================

def print_table():
    """Imprime la tabla hash completa"""
    print("\n📊 TABLA HASH")
    print("=" * 50)
    for i, lista in enumerate(hash_table):
        if lista:
            elementos = " -> ".join(str(x) for x in lista)
            print(f"SLOT [{i:2d}] : {elementos}")
        else:
            print(f"SLOT [{i:2d}] : NULL")
    print("=" * 50)

def get_stats():
    """Obtiene estadísticas de la tabla"""
    total = sum(len(lista) for lista in hash_table)
    ocupados = sum(1 for lista in hash_table if lista)
    max_size = max((len(lista) for lista in hash_table), default=0)
    
    print("\n📈 ESTADÍSTICAS")
    print("-" * 40)
    print(f"Total elementos: {total}")
    print(f"Slots ocupados: {ocupados}/{slots}")
    print(f"Factor de carga: {total/slots:.2f}")
    print(f"Máximo en slot: {max_size}")
    print("-" * 40)
    
    return {'total': total, 'ocupados': ocupados, 'max': max_size}

# ============================================
# PROGRAMA PRINCIPAL
# ============================================

def main():
    # Inicializar
    init()
    
    # Insertar elementos
    print("\n--- INSERTANDO ---")
    elementos = [234, 543, 123, 103, 1004, 555, 29, 93, 44]
    for elem in elementos:
        insert(elem)
    
    # Mostrar tabla
    print_table()
    get_stats()
    
    # Probar búsquedas
    print("\n--- BUSCANDO ---")
    resultado = search(543)
    if resultado:
        slot, idx = resultado
        print(f"🔍 543 encontrado en slot {slot}, posición {idx}")
    else:
        print("🔍 543 no encontrado")
    
    resultado = search(999)
    if resultado:
        slot, idx = resultado
        print(f"🔍 999 encontrado en slot {slot}, posición {idx}")
    else:
        print("🔍 999 no encontrado")
    
    # Probar búsqueda simple
    print("\n--- BÚSQUEDA SIMPLE ---")
    print(f"Slot de 123: {search_simple(123)}")
    print(f"Slot de 999: {search_simple(999)}")
    
    # Eliminar
    print("\n--- ELIMINANDO ---")
    delete(543)
    delete(999)
    
    # Insertar duplicado para probar
    print("\n--- INSERTANDO DUPLICADO ---")
    insert(123)  # Ya existe, se inserta otra vez
    
    print_table()
    get_stats()
    
    # Probar eliminación de todos los duplicados
    print("\n--- ELIMINANDO TODOS LOS 123 ---")
    delete_all(123)
    print_table()

if __name__ == "__main__":
    main()