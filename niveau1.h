#pragma once

#include "salle.h"

// Niveau 1 : le palais du Roi Tresin
namespace niveau1
{
	enum NumSalle
	{
		JARDINS,
		SALLE_DE_BAL,
		GALERIE,
		SALON,
		CUISINES,
		APPARTEMENTS,
		SALLE_DU_TRONE,
		NOMBRE_DE_SALLES
	};

	const Salle& salle(int num);
}
