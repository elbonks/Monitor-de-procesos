# Monitor de procesos Linux

Monitor de procesos en C que obtiene información de `/proc`, muestra los 15 procesos principales y permite ordenar por memoria RAM o PID.

## Requisitos

- Linux (o WSL2 con una distribución Linux).
- GCC y GNU Make.
- Una terminal interactiva.

## Compilar

```bash
make
```

## Ejecutar

```bash
./mini-htop
```

También puedes usar `make run`.

## Controles

- `m`: ordenar por uso de RAM (mayor a menor).
- `p`: ordenar por PID (menor a mayor).
- `q`: salir.
- `Ctrl+C`: salir; el programa restaura la configuración de la terminal.

La tabla se actualiza aproximadamente cada segundo. La memoria mostrada es la memoria residente (VmRSS) en MiB, leída de `/proc/PID/status`. Algunos procesos pueden desaparecer entre el recorrido de `/proc` y la lectura de su fichero; se omiten de forma normal.

## Limpiar los archivos compilados

```bash
make clean
```
