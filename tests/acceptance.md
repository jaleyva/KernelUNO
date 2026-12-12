# KernelUNO Alpha 1 — Pruebas de aceptación

| ID | Prueba | Acción | Resultado esperado |
|---|---|---|---|
| T01 | Boot | Reset de placa | Banner KernelUNO 2.0 Alpha 1 |
| T02 | Help | `help` | Lista de comandos |
| T03 | Uptime | `uptime` dos veces | Tiempo creciente |
| T04 | RAM | `free` | Estimación en bytes |
| T05 | Scheduler | `tasks` | shell, heartbeat, monitor |
| T06 | GPIO ON/OFF | `gpio 7 on`, `gpio 7 off` | LED externo conmuta |
| T07 | GPIO inválido | `gpio 1 on` | Error; sin escritura |
| T08 | PWM válido | `pwm 9 128` | Salida PWM en D9 |
| T09 | PWM inválido | `pwm 8 128` | Mensaje de uso |
| T10 | Logger | `dmesg` | Eventos en orden cronológico |
| T11 | Buffer | Enviar línea > 47 caracteres | Rechazo sin corrupción |
| T12 | Watchdog | `reboot` | Reinicio de la placa |

## Registro de ejecución

Completar después de probar en una placa real:

- Fecha:
- Placa:
- Versión Arduino AVR Boards:
- Resultado de compilación:
- Resultado T01-T12:
- Observaciones:
