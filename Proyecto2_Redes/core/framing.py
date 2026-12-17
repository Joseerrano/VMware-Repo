import socket

TAMANO_MAXIMO = 65536


def enviar_mensaje(sock: socket.socket, tipo: int, payload: bytes) -> None:
    length = 1 + len(payload)
    encabezado_length = length.to_bytes(4, byteorder="big")
    encabezado_tipo = tipo.to_bytes(1, byteorder="big")
    mensaje_completo = encabezado_length + encabezado_tipo + payload
    sock.sendall(mensaje_completo)


def _recibir_exacto(sock: socket.socket, cantidad: int) -> bytes:
    datos = b""
    while len(datos) < cantidad:
        trozo = sock.recv(cantidad - len(datos))
        if trozo == b"":
            raise ConnectionError("La conexión se cerró antes de completar el mensaje.")
        datos += trozo
    return datos


def recibir_mensaje(sock: socket.socket) -> tuple[int, bytes]:
    bytes_length = _recibir_exacto(sock, 4)
    length = int.from_bytes(bytes_length, byteorder="big")

    if length < 1 or length > TAMANO_MAXIMO:
        raise ValueError(f"Length fuera de rango: {length}")

    resto = _recibir_exacto(sock, length)
    tipo = resto[0]
    payload = resto[1:]

    return tipo, payload
    