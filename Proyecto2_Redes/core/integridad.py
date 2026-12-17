import hmac
import hashlib


def calcular_hmac(k_mac: bytes, tipo: int, iv: bytes, texto_cifrado: bytes) -> bytes:
    datos = tipo.to_bytes(1, byteorder="big") + iv + texto_cifrado
    return hmac.new(k_mac, datos, hashlib.sha256).digest()


def verificar_hmac(k_mac: bytes, tipo: int, iv: bytes, texto_cifrado: bytes, hmac_recibido: bytes) -> bool:
    esperado = calcular_hmac(k_mac, tipo, iv, texto_cifrado)
    # compare_digest evita filtrar info por tiempo de respuesta
    return hmac.compare_digest(esperado, hmac_recibido)
