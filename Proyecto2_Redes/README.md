# Proyecto N° 2: Las Siete Casas y los siete defectos fatídicos

Universidad de Costa Rica  
Facultad de Ingeniería  
Escuela de Ciencias de la Computación e Informática  

Curso: Redes de Comunicación de Datos (CI-0121)  
Profesora: Maeva Murcia Meléndez  
Ciclo lectivo: Semestre II - 2026  

## Descripción del proyecto

Este proyecto consiste en el diseño e implementación de un flujo Servidor - Cliente que provee distintos tipos de servicio: Login, agregar/consulta/borrar datos (en base a los permisos de cada usuario) y cierre de emergencia.

## Instrucciones de ejecución

Cabe recalcar que la ejecución de este proyecto fue realizado en una máquina Ubuntu, por ende, los comandos funcionan en dicho sistema operativo (En Windows o Mac los comandos pueden cambiar un poco). Este proyecto fue desarrollado en Python.

1. **Dependencias**

    ```bash
    # Instalar pip (Gestor de paquetes de Python)
    sudo apt install python3-pip

    # Instalar biblioteca "cryptography"
    pip3 install cryptography

    # En caso de error en la ĺínea previa, instalar biblioteca "cryptography" con esta bandera
    pip3 install --break-system-packages cryptography

    ```

2. **Creación de usuarios**

    ```bash
    # Añadir un usuario con permisos de admin (jefe)
    python3 servidor.py adduser <nombre> jefe

    # Añadir un usuario regular (integrante)
    python3 servidor.py adduser <nombre> integrante

    # Añadir un usuario hacinado (integrante)
    python3 servidor.py adduser <nombre> hacinado

    ```

3. Terminal 1: **Arranque del servidor**

    Se coloca la IP ```0.0.0.0``` para que el servidor escuche en todas las interfaces de red de la máquina. Si quisieras colocar la IP de tu máquina, el servidor de la red únicamente escuchará a las IP especificadas y esta IP debe ser la real de tu máquina (averiguas dicha IP con el comando en terminal: hostname -I).

    ```bash
    
    python3 servidor.py run --host 0.0.0.0 --port 6005

    ```

4. Terminal 2: **Arranque de un cliente**

    ```bash
    
    python3 cliente.py 127.0.0.1 6005

    ```

    Debe de pedir el nombre de usuario, su contraseña y el éxito o fallo del login.

5. Terminal 2: **Agregar y consultar**

    En el menú de opciones para realizar:

    - **Opción 1 (Consultar información):** Ve los registros según el ID.
    - **Opción 2 (Agregar información):** Escribir algún secreto.

6. Terminal 2: **Borrar (únicamente el jefe puede)**

    En el menú de opciones para realizar:

    - **Opción 3 (Borrar información):** Se necesita un ID de registro al cual borrar. Puedes verificar los registros a borrar o el estado de los registros después de borrar con la opción 1.

7. Terminal 2: **Cierre de emergencia**

    - **Opción 4 (Cierre de emergencia):** En la terminal 1 (la del servidor) se mostrará CIERRE DE EMERGENCIA ACTIVADO POR ```<usuario>```, el proceso del servidor finaliza, los datos (folder boveda_data) de la bóveda son eliminados.

    En caso de querer volver a ejecutar el servicio Servidor - Cliente, debes de repetir los pasos 2, 3 y 4 para volver a establecer una sesión.

## Estudiantes

**Nombre**: Melisa Alvarado Vargas  
**Carnet**: C4C371  
**Correo**: [MELISA.ALVARADO@ucr.ac.cr](MELISA.ALVARADO@ucr.ac.cr)

**Nombre**: Daniel Rodríguez Ruiz  
**Carnet**: C4J199  
**Correo**: [DANIEL.RODRIGUEZRUIZ@ucr.ac.cr](DANIEL.RODRIGUEZRUIZ@ucr.ac.cr)

**Nombre**: José Andrés Serrano Chavarría  
**Carnet**: C4J967  
**Correo**: [JOSE.SERRANOCHAVARRIA@ucr.ac.cr](JOSE.SERRANOCHAVARRIA@ucr.ac.cr)