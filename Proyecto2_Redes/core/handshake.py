import secrets

# RFC 3526, grupo 14 (2048 bits)
P = int(
    "FFFFFFFFFFFFFFFFC90FDAA22168C234C4C6628B80DC1CD1"
    "29024E088A67CC74020BBEA63B139B22514A08798E3404DD"
    "EF9519B3CD3A431B302B0A6DF25F14374FE1356D6D51C245"
    "E485B576625E7EC6F44C42E9A637ED6B0BFF5CB6F406B7ED"
    "EE386BFB5A899FA5AE9F24117C4B1FE649286651ECE45B3D"
    "C2007CB8A163BF0598DA48361C55D39A69163FA8FD24CF5F"
    "83655D23DCA3AD961C62F356208552BB9ED529077096966D"
    "670C354E4ABC9804F1746C08CA18217C32905E462E36CE3B"
    "E39E772C180E86039B2783A2EC07A28FB5C55DF06F4C52C9"
    "DE2BCBF6955817183995497CEA956AE515D2261898FA0510"
    "15728E5A8AACAA68FFFFFFFFFFFFFFFF",
    16,
)
G = 2

TIPO_HELLO = 0x01
TIPO_HELLO_ACK = 0x02


def generar_claves() -> tuple[int, int]:
    privado = secrets.randbelow(P - 3) + 2
    publico = pow(G, privado, P)
    return privado, publico


def calcular_secreto(privado: int, publico_ajeno: int) -> int:
    return pow(publico_ajeno, privado, P)


def entero_a_bytes(n: int) -> bytes:
    # P mide 2048 bits = 256 bytes
    return n.to_bytes(256, byteorder="big")


def bytes_a_entero(b: bytes) -> int:
    return int.from_bytes(b, byteorder="big")


def hacer_handshake_cliente(sock) -> bytes:
    from core import framing

    a, A = generar_claves()
    framing.enviar_mensaje(sock, TIPO_HELLO, entero_a_bytes(A))

    _, payload = framing.recibir_mensaje(sock)
    B = bytes_a_entero(payload)

    K = calcular_secreto(a, B)
    return entero_a_bytes(K)


def hacer_handshake_servidor(sock) -> bytes:
    from core import framing

    _, payload = framing.recibir_mensaje(sock)
    A = bytes_a_entero(payload)

    b, B = generar_claves()
    framing.enviar_mensaje(sock, TIPO_HELLO_ACK, entero_a_bytes(B))

    K = calcular_secreto(b, A)
    return entero_a_bytes(K)
    