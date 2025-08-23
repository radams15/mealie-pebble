var Mealie = {
    token: null,
    base: null,

    setBase: function(newBase) {
        this.base = newBase;
    },

    setToken: function(newToken) {
        this.token = newToken;
    },

    _apiGet: function(path, data, callback) {
        console.log(`${this.base}/api/${path}`)

        const xhttp = new XMLHttpRequest();

        xhttp.onload = function() {
            var json = JSON.parse(this.responseText);
            callback(json);
        }

        xhttp.open("GET", `${this.base}/api/${path}`);
        xhttp.setRequestHeader('Authorization', `Bearer ${this.token}`);
        xhttp.send(data); 
    },

    getShoppingLists: function(callback) {
        this._apiGet('households/shopping/lists', {}, function(data) {
                callback(data.items.map(
                    (x) =>
                        [x.name, x.id]
                ));
        });
    },
    getShoppingListItems: function(callback) {
        this._apiGet('households/shopping/items', {}, function(data) {
            callback(data.items.map(
                (x) => [x.display, x.id]
            ));
        });
    },
    getRecipes: function(callback) {
        this._apiGet('recipes', {}, function(data) {
            callback(data.items.map(
                (x) => [x.name, x.id]
            ));
        });
    },
    getRecipe: function(id, callback) {
        this._apiGet(`recipes/${id}`, {}, function(data) {
            callback(
                data.name,
                data.recipeIngredient.map((x) => [x.display]),
                data.recipeInstructions.map((x) => [x.text]),
                data.id
            )
        });
    },
    getMealplans: function(callback) {
        this._apiGet('households/mealplans', {}, function(data) {
            callback(data.items.map(
                (x) => [x.recipe.name, x.date, x.recipe.id]
            ));
        });
    },
};


module.exports = Mealie;
