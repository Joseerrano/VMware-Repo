""" Tipos de mensaje del protocolo "La Ratonera"

- Cada tipo ocupa 1 byte dentro del framing (core/framing.py: el byte de tipo
  va justo después del prefijo de longitud de 4 bytes). 
- Los dos primeros (HELLO) viajan en claro, antes de que exista canal cifrado 
- El resto siempre va ya protegido con AES-CBC + HMAC-SHA256
"""

# Fase de establecimiento de clave (en claro, antes del canal seguro)
TIPO_HELLO     = 0x01   # cliente -> servidor: A (Diffie-Hellman)
TIPO_HELLO_ACK = 0x02   # servidor -> cliente: B (Diffie-Hellman)

# Autenticación (ya dentro del canal cifrado) 
TIPO_LOGIN      = 0x10     # cliente -> servidor: {"usuario", "contrasena", "seq"}
TIPO_LOGIN_OK   = 0x11     # servidor -> cliente: {"token", "perfil", "seq"}
TIPO_LOGIN_FAIL = 0x12     # servidor -> cliente: ERROR DE LOGIN

# Comandos (requieren login previo) 
TIPO_CMD_ASK = 0x20     # {"token", "seq"}
TIPO_CMD_ADD = 0x21     # {"token", "dato", "seq"}
TIPO_CMD_DEL = 0x22     # {"token", "id_dato", "seq"}   (solo jefe)
TIPO_CMD_END = 0x23     # {"token", "seq"}              (solo jefe)

# Respuestas genéricas 
TIPO_RET_OK    = 0x30   # éxito
TIPO_RET_UNKN  = 0x31   # ERROR: Dato no se encuentra en la base de datos
TIPO_RET_EXIST = 0x32   # ERROR: Dato ya se encuentra en la base de datos

# Mensajes de error
TIPO_ERR_TYPE    = 0xF0   # Type desconocido
TIPO_ERR_MSG     = 0xF1   # Los campos del mensaje del cliente no calzan con el formato
TIPO_ERR_LEN     = 0xF2   # Longitud inválida
TIPO_ERR_SESION  = 0xF3   # El mensaje del cliente rompe con el flujo de la sesión
TIPO_ERR_ALLOW   = 0xF4   # El cliente no tiene permisos para ejecutar la operación solicitada
TIPO_ERR_SERV    = 0xF5   # Error interno del servidor
