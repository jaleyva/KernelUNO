# KernelUNO 2.0 Alpha 1

Mini-kernel educativo para Arduino UNO R3 (ATmega328P), con multitarea cooperativa.

## Estado de esta entrega

Incluye:
- Arranque modular del kernel.
- Scheduler cooperativo periódico.
- Tres tareas: shell, heartbeat y monitor.
- HAL GPIO con validación de pines.
- PWM en pines compatibles con Arduino UNO.
- Shell serie a 115200 baudios.
- Monitor básico de SRAM y uptime.
- Logger circular con orden cronológico.
- Reinicio mediante watchdog AVR.

No incluye todavía:
- Cambio de contexto preventivo.
- Aislamiento de memoria o privilegios.
- VFS ni persistencia EEPROM.
- Scripts y alias de KernelUNO 1.0.
- Gestión de tareas bloqueadas o eliminación dinámica.

## Requisitos

- Arduino IDE 2.x (o Arduino CLI).
- Placa: Arduino UNO.
- Paquete de placas: Arduino AVR Boards.
- Puerto serie: 115200 baudios.

## Instalación

1. Descomprime `KernelUNO_2_0_Alpha.zip`.
2. Abre la carpeta `KernelUNO_2_0_Alpha`.
3. Abre `KernelUNO_2_0_Alpha.ino` con Arduino IDE.
4. Selecciona **Arduino Uno** en Herramientas > Placa.
5. Selecciona el puerto correcto.
6. Compila y carga el programa.

La carpeta `src/` está organizada en subdirectorios. El constructor moderno de Arduino compila recursivamente el contenido de `src/`.

## Comandos

```text
help
uname
uptime
free
tasks
gpio 13 on
gpio 13 off
gpio 13 toggle
read 7
pwm 9 128
dmesg
clear
reboot
```

### GPIO

- D0 y D1 están reservados para UART y no se pueden controlar desde la shell.
- D2-D13 son aceptados por el driver.
- D13 también se utiliza como LED de heartbeat; controlarlo desde la shell modifica ese comportamiento.
- PWM solo está disponible en D3, D5, D6, D9, D10 y D11.
- `read` configura el pin como `INPUT_PULLUP`.

## Diseño del scheduler

El scheduler es cooperativo y no realiza cambios de contexto. Cada tarea se ejecuta hasta que su función retorna. Por ello:
- No utilizar `delay()` dentro de las tareas.
- Evitar bucles largos.
- Dividir operaciones largas en pasos pequeños.
- Las tareas deben retornar rápidamente.

El campo `priority` se conserva para evolución futura y diagnóstico, pero Alpha 1 ejecuta las tareas en orden de registro. No implementa aún planificación por prioridades.

## Pruebas de aceptación manuales

1. **Arranque:** abrir monitor serie a 115200. Debe aparecer `KernelUNO 2.0 Alpha 1`.
2. **Shell:** ejecutar `help`; debe imprimirse la lista de comandos.
3. **Uptime:** ejecutar `uptime`; el contador debe avanzar.
4. **Memoria:** ejecutar `free`; debe mostrar una estimación de SRAM libre.
5. **Tareas:** ejecutar `tasks`; deben aparecer `shell`, `heartbeat` y `monitor`.
6. **GPIO:** conectar un LED con resistencia de 220-330 ohmios entre D7 y GND; ejecutar `gpio 7 on` y `gpio 7 off`.
7. **Lectura:** ejecutar `read 7`; como el pin se configura con pull-up interno, sin conexión debe leerse HIGH.
8. **PWM:** conectar un LED con resistencia a D9; ejecutar `pwm 9 64` y después `pwm 9 200`.
9. **Validación:** `gpio 1 on` y `pwm 8 128` deben mostrar error/uso, no actuar sobre el pin.
10. **Logger:** ejecutar varias operaciones y `dmesg`; las entradas deben aparecer de la más antigua a la más reciente.
11. **Entrada larga:** introducir más de 47 caracteres; debe rechazarse la línea sin sobrescribir el buffer.
12. **Reinicio:** ejecutar `reboot`; la placa debe reiniciarse mediante watchdog.

## Compilación reproducible (opcional)

Con Arduino CLI instalado:

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno KernelUNO_2_0_Alpha
arduino-cli upload -p PORT --fqbn arduino:avr:uno KernelUNO_2_0_Alpha
```

Sustituir `PORT` por el puerto real, por ejemplo `COM3` o `/dev/ttyACM0`.

## Limitaciones conocidas de Alpha 1

- La medición de SRAM es una estimación del espacio entre heap y stack en AVR.
- No se reserva ni protege una pila independiente por tarea: todas las tareas comparten la pila de ejecución normal.
- El scheduler no puede interrumpir una tarea que no retorna.
- El reinicio watchdog está implementado para AVR.
- No se ha ejecutado una compilación en hardware en este entorno; compilar con Arduino AVR Boards y realizar las pruebas de aceptación antes de usarlo.
