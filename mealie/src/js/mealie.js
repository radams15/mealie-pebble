var ajax;

try {
    ajax = require('ajax');
} catch {
    ajax = require('ajax-for-node');
}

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
        ajax({
            url: `${this.base}/api/${path}`,
            type: 'GET',
            headers: { Authorization: `Bearer ${this.token}` },
            success: function(data, status, xhr) {
                callback(data);
            },
            error: function (xhr, status, error) {
                console.log(xhr, status, error)
            }
        }, function(data) { callback(JSON.parse(data)) });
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
    }
};


module.exports = Mealie;
