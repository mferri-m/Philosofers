# Philosophers - 42 Project

Un proyecto que simula el problema clásico de los filósofos comensales usando threads y mutexes.

## 📋 Descripción

Los filósofos se sientan alrededor de una mesa circular con un plato de espaguetis. Entre cada filósofo hay un tenedor. Para comer, un filósofo necesita tomar los dos tenedores que están a su lado (izquierdo y derecho).

### Reglas del juego:
- Los filósofos no hablan entre ellos
- No saben cuándo otro filósofo va a morir
- No necesitan decirse cuándo han terminado de comer
- Cuando un filósofo termina de comer, deja los tenedores y empieza a dormir
- Cuando despierta, empieza a pensar
- La simulación para cuando un filósofo muere de hambre

## 🚀 Uso

```bash
# Compilar el proyecto
make

# Ejecutar el programa
./philo <num_philos> <time_to_die> <time_to_eat> <time_to_sleep> [meals_count]
```

### Parámetros:
- **num_philos**: Número de filósofos (1-250)
- **time_to_die**: Tiempo en ms antes de que un filósofo muera
- **time_to_eat**: Tiempo en ms que tarda en comer
- **time_to_sleep**: Tiempo en ms que pasa durmiendo
- **meals_count**: [Opcional] Número de comidas que cada filósofo debe comer

### Ejemplos:

```bash
# 5 filósofos, nadie debería morir
./philo 5 800 200 200

# 4 filósofos con límite de comidas
./philo 4 410 200 200 7

# Caso especial: 1 filósofo (debería morir)
./philo 1 800 200 200
```

## 🏗️ Estructura del Proyecto

```
Philosofers/
├── Makefile              # Sistema de construcción
├── README.md             # Este archivo
├── includes/
│   └── philo.h          # Definiciones y prototipos
├── src/
│   ├── main.c           # Función principal
│   ├── init.c           # Inicialización de recursos
│   ├── philosopher.c    # Rutina principal del filósofo
│   ├── routine.c        # Acciones del filósofo (eat, sleep, think)
│   ├── monitor.c        # Monitoreo de muerte y finalización
│   ├── actions.c        # Gestión de salida y acciones
│   ├── utils.c          # Funciones auxiliares thread-safe
│   ├── cleanup.c        # Liberación de recursos
│   ├── time.c           # Gestión del tiempo
│   └── validation.c     # Validación de argumentos
├── obj/                 # Archivos objeto (generados)
└── tests/               # Scripts de pruebas
```

## 🛠️ Comandos del Makefile

### Construcción:
- `make` - Compilar el proyecto
- `make debug` - Compilar con flags de debug y sanitizers
- `make re` - Limpiar y recompilar

### Testing:
- `make test` - Ejecutar suite básica de pruebas
- `make test-death` - Probar escenarios de muerte
- `make test-no-death` - Probar escenarios de supervivencia
- `make benchmark` - Ejecutar benchmarks de rendimiento
- `make valgrind` - Ejecutar con detector de memory leaks
- `make helgrind` - Ejecutar con detector de race conditions

### Mantenimiento:
- `make clean` - Eliminar archivos objeto
- `make fclean` - Eliminar todos los archivos generados
- `make norm` - Ejecutar norminette
- `make help` - Mostrar ayuda

## 🧪 Testing y Debug

### Pruebas básicas:
```bash
make test
```

### Debugging con herramientas:
```bash
# Detectar memory leaks
make valgrind

# Detectar race conditions
make helgrind

# Versión con sanitizers
make debug
```

### Casos de prueba importantes:
- `./philo 1 800 200 200` - Un filósofo debe morir
- `./philo 5 800 200 200` - Nadie debe morir
- `./philo 4 410 200 200` - Límite ajustado
- `./philo 200 800 200 200 7` - Muchos filósofos

## 📊 Optimizaciones Implementadas

### Prevención de Deadlocks:
- Orden de adquisición de tenedores para filósofos pares/impares
- Verificación de estado antes de tomar recursos

### Optimizaciones de Rendimiento:
- Offset inicial para filósofos pares
- Tiempo de pensamiento calculado dinámicamente
- Verificaciones mínimas en loops críticos

### Thread Safety:
- Mutexes para todas las operaciones compartidas
- Funciones thread-safe para acceso a datos
- Sincronización precisa de inicio

## 🎯 Normas de 42

✅ **Norminette**: Código conforme a las normas de 42  
✅ **Gestión de memoria**: Sin memory leaks  
✅ **Gestión de errores**: Manejo robusto de errores  
✅ **Makefile**: Compilación con flags apropiados  
✅ **Thread safety**: Sin data races  

## 🐛 Debugging Tips

1. **Memory leaks**: Usar `make valgrind`
2. **Race conditions**: Usar `make helgrind`
3. **Timing issues**: Aumentar tiempos de prueba
4. **Deadlocks**: Verificar orden de adquisición de mutexes

## 📈 Métricas de Calidad

- **0 memory leaks** detectados con Valgrind
- **0 data races** detectados con Helgrind
- **Thread-safe** en todas las operaciones
- **Scalable** hasta 250 filósofos

## 🤝 Autor

**marferri** - 42 School Student

---

*Proyecto desarrollado como parte del curriculum de 42 School*