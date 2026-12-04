#pragma once

#include "salle.h"
#include "sauvegarde.h"
#include <span>

// Niveau 2 : le Spacerunner
namespace niveau2
{
	enum NumSalle
	{
		PASSERELLE,                // étage 4
		ASCENSEUR,
		COULOIR_ETAGE3,            // quartier des officiers
		SALLE_DE_VIE_OFFICIERS,
		CHAMBRE_WONG,
		CHAMBRE_VAN_HOUTEN,
		CHAMBRE_MEREDITH,
		SALLE_DE_VIE_LIEUTENANTS,
		BUREAU_DETMER,
		BUREAU_LAWRENCE,
		BUREAU_BRETT,
		COULOIR_ETAGE2,            // espaces de vie des soldats
		DORTOIR_SOLDATS,
		SALLE_D_EAU,
		COULOIR_ETAGE1,            // salles communes
		REFECTOIRE,
		CUISINES,
		SALLE_POLYVALENTE,
		COULOIR_ETAGE0,            // infirmerie et armement
		INFIRMERIE,
		DORTOIR_INFIRMERIE,
		SALLE_DES_ARMES,
		SALLE_DES_MISSILES,
		SALLE_DES_MACHINES,        // étage -1
		NOMBRE_DE_SALLES
	};

	const Salle& salle(int num);

	// Les variables du niveau, pour la sauvegarde
	std::span<const VariableSauvegardee> variables_a_sauvegarder();

	// Detmer a-t-il reçu la carte et van Houten sa potion ?
	bool carte_et_potion_donnees();
}
