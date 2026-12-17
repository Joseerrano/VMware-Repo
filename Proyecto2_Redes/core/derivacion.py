import hashlib


def derivar_claves(k: bytes) -> tuple[bytes, bytes]:
    """ 4 claves con K: cifrado y MAC 
        (una por cada dirección cliente <-> servidor) """

    k_enc_cs = hashlib.sha256(b"ENC-CS" + k).digest()   # cliente -> servidor
    k_enc_sc = hashlib.sha256(b"ENC-SC" + k).digest()   # servidor -> cliente
    k_mac_cs = hashlib.sha256(b"MAC-CS" + k).digest()   # cliente -> servidor
    k_mac_sc = hashlib.sha256(b"MAC-SC" + k).digest()   # servidor -> cliente
    
    return k_enc_cs, k_enc_sc, k_mac_cs, k_mac_sc
