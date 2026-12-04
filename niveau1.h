#pragma once

#include "salle.h"
#include "sauvegarde.h"
#include <span>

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

	// Les variables du niveau, pour la sauvegarde
	std::span<const VariableSauvegardee> variables_a_sauvegarder();
}
