#import <Foundation/Foundation.h>

/*
 * Testo dell'interfaccia: la chiave è la frase italiana originale.
 * Su un dispositivo in italiano resta tale (it.lproj non ha voci),
 * nelle altre lingue arriva la traduzione da en.lproj.
 */
#define NFL(text) NSLocalizedString(text, nil)
