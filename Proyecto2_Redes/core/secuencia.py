class ControlSecuencia:
    def __init__(self):
        self.ultimo_aceptado = -1

    def validar(self, seq: int) -> bool:
        if seq > self.ultimo_aceptado:
            self.ultimo_aceptado = seq
            return True
        return False
        