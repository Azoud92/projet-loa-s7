#ifndef MENU_MODEL_HPP
#define MENU_MODEL_HPP

#include "../../../utils/hpp/Observable.hpp"
#include <vector>
#include <string>

/**
 * @class MenuModel
 * @brief Modèle représentant le menu principal du jeu (pattern MVC).
 * Implémente l'interface Observable.
 */
class MenuModel final : public Observable {
    public:
        /**
         * @brief Constructeur de MenuModel.
         */
        MenuModel();        

        /**
         * @brief Renvoie l'index de l'option actuellement sélectionnée.
         * @return Index de l'option sélectionnée.
         */
        int getSelection() const;       

    protected:
        /**
         * @brief Renvoie les options du menu.
         * @return Référence constante vers le vecteur d'options.
         */
        const std::vector<std::string>& getOptions() const;

        /**
         * @brief Définit l'index de l'option actuellement sélectionnée.
         * @param selection Index de l'option à sélectionner.
         */
        void setSelection(int selection);

        friend class MenuController;
            
    private:
        std::vector<std::string> options; ///< Options du menu.
        int selection; ///< Index de l'option actuellement sélectionnée.
};

#endif // MENU_MODEL_HPP