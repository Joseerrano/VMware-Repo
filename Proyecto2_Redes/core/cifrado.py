import os
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from cryptography.hazmat.primitives import padding


def cifrar(k_enc: bytes, datos: bytes) -> tuple[bytes, bytes]:
    iv = os.urandom(16)

    padder = padding.PKCS7(128).padder()
    datos_rellenados = padder.update(datos) + padder.finalize()

    cifrador = Cipher(algorithms.AES(k_enc), modes.CBC(iv)).encryptor()
    texto_cifrado = cifrador.update(datos_rellenados) + cifrador.finalize()

    return iv, texto_cifrado


def descifrar(k_enc: bytes, iv: bytes, texto_cifrado: bytes) -> bytes:
    descifrador = Cipher(algorithms.AES(k_enc), modes.CBC(iv)).decryptor()
    datos_rellenados = descifrador.update(texto_cifrado) + descifrador.finalize()

    unpadder = padding.PKCS7(128).unpadder()
    datos = unpadder.update(datos_rellenados) + unpadder.finalize()

    return datos
    