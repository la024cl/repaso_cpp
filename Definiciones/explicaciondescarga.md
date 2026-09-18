# Instalar WSL + Ubuntu y conectarlo con VS Code para programar en C++
Windows Subsystem for Linux · Ubuntu · Visual Studio Code · g++


https://subsequent-barracuda-d4f.notion.site/Configuraciones-para-proyectos-3c434bf1ae65800c97f1d7f4a27a3fa8#1a684fd0c9664ba4b7a9d05f94860cd1

## Parte I. Instalar WSL y Ubuntu

* Paso 1. Verificar la versión de Windows
Presiona Windows + R, escribe el siguiente comando y presiona Enter:
![explicacion](image.png)

* Paso 2. Abrir PowerShell como administrador
1. Abre el menú Inicio.
2. Busca PowerShell.
3. Haz clic derecho sobre Windows PowerShell.
4. Selecciona "Ejecutar como administrador".


* Paso 3. Instalar WSL

En PowerShell, ejecuta:


![2](image-1.png)

Cuando termine el proceso, reinicia el computador.


* Paso 4. Verificar la instalación
- Después de reiniciar, abre PowerShell de nuevo y ejecuta:
- ![3](image-2.png)

Debería aparecer algo similar a:


![4](image-3.png)


Lo importante es que Ubuntu esté usando VERSION 2. Si aparece la versión 1, corrígelo con:
wsl --set-version Ubuntu 2

## Parte II. Configurar Ubuntu

* Paso 5. Abrir Ubuntu por primera vez
Desde el menú Inicio de Windows, busca Ubuntu y abre la aplicación.
- Después pedirá crear un nombre de usuario y una contraseña de Linux, por ejemplo:
Enter new UNIX username: estudiante
Nota: La contraseña no se muestra mientras se escribe — esto es normal en Linux. Este usuario y contraseña son de Ubuntu, no tienen que coincidir con los de Windows.

* Paso 6. Actualizar Ubuntu
Dentro de la terminal de Ubuntu, ejecuta:

![5](image-4.png)


Ubuntu pedirá la contraseña creada en el paso anterior. Luego ejecuta:


![6](image-5.png)

Esto actualiza los paquetes disponibles en la distribución.

* Paso 7. Instalar herramientas básicas
Ejecuta:

![7](image-6.png)

Esto instala, entre otras cosas, el compilador g++ y git. Puedes comprobar la instalación de git con:
git --version


## Parte III. Conectar Ubuntu con VS Code

* Paso 8. Instalar la extensión WSL en VS Code



![8](image-7.png)

Abre VS Code en Windows, ve al ícono de Extensiones (Ctrl+Shift+X), busca "WSL" (de Microsoft) e instálala. Esta extensión permite que VS Code se conecte directamente a Ubuntu.


![9](image-8.png)

* Paso 9. Abrir tu carpeta de proyecto con 'code .'
En la terminal de Ubuntu, crea o entra a la carpeta donde trabajarás, por ejemplo:
mkdir talleres && cd talleres
* 
![10](image-9.png)

Luego ejecuta:
code .
![11](image-10.png)

Esto abre VS Code conectado a Ubuntu. Confírmalo revisando la esquina inferior izquierda: debe decir "WSL: Ubuntu".

* Paso 10. Instalar la extensión C/C++

Ya conectado por WSL, ve otra vez a Extensiones y busca "C/C++"

 
![12](image-11.png)


Con esto, VS Code queda listo para escribir, compilar y ejecutar código en C++ dentro de Ubuntu.

* Paso 11. Compilar y ejecutar un programa
Desde la terminal integrada de VS Code (Ctrl + `), usa la siguiente línea para compilar cualquier archivo .cpp:
   g++ --version

![13](image-12.png)



- cd + nombre:  navegar en carpetas
- cd .. : salir de la carpeta

Lo primero que debe hacerse es usat git pull porque bajo todos los cambios de todas las ramas del github remoto al local

- git switch + nombre: entrar a la rama
- git branch + nombre: crear rama
- git add .  : añadir cambios de todos los archivos
- git add (segundo.md): para guardar un ese archivo 
- git commint -m "cambios realizados": guardar archivos en el repositorio 
- git push origin + nombre de la rama: subir los cambios del github local al remoto
- git pull origin + nombre de la rama: subir cambios del github remoto al local 

- git push: envia todos los cambios al github remoto  

- mkdir + nombre de la carpeta: para crear la carpeta
- cd + nombre de la carpeta: para abrir la carpeta

Sugerencia: Cuando un compañero haga un cambio suba los archivos al repositorio remoto, tu como usuario tienes que bajar esos repositorios del remoto al local usando git pull origin y la rama que quieras usar.

