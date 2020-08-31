#include "catch.hpp"

#include <bsoncxx/builder/stream/document.hpp>

#include <boson/stdx/optional.hpp>

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>

#include <mangrove/macros.hpp>
#include <mangrove/model.hpp>
#include <mangrove/nvp.hpp>
#include <mangrove/query_builder.hpp>

namespace nested_documents_tests {

template <typename T>
using Arr = std::vector<T>;

template <typename T>
struct Obj {
    T val{};
    T val1{};
    T val2{};
    T val3{};
    //T val4{};
    //T val5{};

    template <class Archive>
    void serialize(Archive& ar) {
		ar(
            CEREAL_NVP(val)
			, CEREAL_NVP(val1)
			, CEREAL_NVP(val2)
			, CEREAL_NVP(val3)
			//, CEREAL_NVP(val4)
			//, CEREAL_NVP(val5)
        );
    }

    bool operator==(const Obj& other) const {
        return std::tie(
            val
			, val1
			, val2
			, val3
			//, val4
			//, val5
        ) == std::tie(
            other.val
			, other.val1
			, other.val2
			, other.val3
			//, other.val4
			//, other.val5
        );
    }
};

// { obj: { val: N } }
struct DocObjInt : public mangrove::model<DocObjInt> {
    Obj<int> obj;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(obj));
    }

    bool operator==(const DocObjInt& other) const {
        return std::tie(obj) == std::tie(other.obj);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_obj_int { obj: { val: 10 } }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocObjInt::setCollection(db["nested_obj_int"]);
    DocObjInt::drop();

    DocObjInt t;

    t.obj.val = 10;

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocObjInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// double nested obj: { obj: { val: { val: N } } }
struct DocObjObjInt : public mangrove::model<DocObjObjInt> {
    Obj<Obj<int>> obj;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(obj));
    }

    bool operator==(const DocObjObjInt& other) const {
        return std::tie(obj) == std::tie(other.obj);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_obj_obj_int { obj: { val1: { val2: 10 } } }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocObjObjInt::setCollection(db["nested_obj_obj_int"]);
    DocObjObjInt::drop();

    DocObjObjInt t;

    t.obj.val1.val2 = 10;

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocObjObjInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// triple nested obj: { obj: { val: { val: { val: N } } } }
struct DocObjObjObjInt : public mangrove::model<DocObjObjObjInt> {
    Obj<Obj<Obj<int>>> obj;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(obj));
    }

    bool operator==(const DocObjObjObjInt& other) const {
        return std::tie(obj) == std::tie(other.obj);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_obj_obj_obj_int { obj: { val1: { val2: { val3: 10 } } } }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocObjObjObjInt::setCollection(db["nested_obj_obj_obj_int"]);
    DocObjObjObjInt::drop();

    DocObjObjObjInt t;

    t.obj.val1.val2.val3 = 10;

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocObjObjObjInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// Nested obj with arr prop: { obj: { val: [10, 20, 30] } }
struct DocObjArrInt : public mangrove::model<DocObjArrInt> {
    Obj<Arr<int>> obj;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(obj));
    }

    bool operator==(const DocObjArrInt& other) const {
        return std::tie(obj) == std::tie(other.obj);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_obj_arr_int { obj: { val: <10` 20` 30> } }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocObjArrInt::setCollection(db["nested_obj_arr_int"]);
    DocObjArrInt::drop();

    DocObjArrInt t;

    t.obj.val = Arr<int>{10, 20, 30};

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocObjArrInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// Nested objs with arr of objs of int: { obj: { arr: [{ val: 10 }, { val: 20 }] } }
struct DocObjArrObjInt : public mangrove::model<DocObjArrObjInt> {
    Obj<Arr<Obj<int>>> obj;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(obj));
    }

    bool operator==(const DocObjArrObjInt& other) const {
        return std::tie(obj) == std::tie(other.obj);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_obj_arr_obj_int { obj: { val: <{ val1: 10 }` { val2: 20 }> } }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocObjArrObjInt::setCollection(db["nested_obj_arr_obj_int"]);
    DocObjArrObjInt::drop();

    DocObjArrObjInt t;

    t.obj.val = Arr<Obj<int>>{{0, 10}, {0, 0, 20}}; // val1 = 10, val2 = 20

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocObjArrObjInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// Nested arr of ints: { arr: [10, 20] }
struct DocArrInt : public mangrove::model<DocArrInt> {
    Arr<int> arr;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(arr));
    }

    bool operator==(const DocArrInt& other) const {
        return std::tie(arr) == std::tie(other.arr);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_arr_int { arr: <10` 20> }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocArrInt::setCollection(db["nested_arr_int"]);
    DocArrInt::drop();

    DocArrInt t;

    t.arr = Arr<int>{10, 20};

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocArrInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// Nested arr of ints: { arr: [[10, 20], [30,40] }
struct DocArrArrInt : public mangrove::model<DocArrArrInt> {
    Arr<Arr<int>> arr;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(arr));
    }

    bool operator==(const DocArrArrInt& other) const {
        return std::tie(arr) == std::tie(other.arr);
    }
    
    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_arr_arr_int { arr: <<10` 20>` <30` 40>> }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocArrArrInt::setCollection(db["nested_arr_arr_int"]);
    DocArrArrInt::drop();

    DocArrArrInt t;

    t.arr = Arr<Arr<int>>{{10, 20}, {30, 40}};

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocArrArrInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// Nested arr of ints: { arr: [[[10, 20], [30, 40]], [[50, 60], [70, 80]]] }
struct DocArrArrArrInt : public mangrove::model<DocArrArrArrInt> {
    Arr<Arr<Arr<int>>> arr;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(arr));
    }

    bool operator==(const DocArrArrArrInt& other) const {
        return std::tie(arr) == std::tie(other.arr);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_arr_arr_arr_int { arr: <<<10` 20>` <30` 40>>` <<50` 60>` <70` 80>>> }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocArrArrArrInt::setCollection(db["nested_arr_arr_arr_int"]);
    DocArrArrArrInt::drop();

    DocArrArrArrInt t;

    t.arr = Arr<Arr<Arr<int>>>{{{10, 20}, {30, 40}}, {{50, 60}, {70, 80}}};

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocArrArrArrInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

// Nested arr of objs with scalar props: { arr: [{ val1: 10 }, { val2: 20 }] }
struct DocArrObjInt : public mangrove::model<DocArrObjInt> {
    Arr<Obj<int>> arr;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(arr));
    }

    bool operator==(const DocArrObjInt& other) const {
        return std::tie(arr) == std::tie(other.arr);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_arr_obj_int { arr: <{ val1: 10 }` { val2: 20 }> }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocArrObjInt::setCollection(db["nested_arr_obj_int"]);
    DocArrObjInt::drop();

    DocArrObjInt t;

    t.arr = Arr<Obj<int>>{{0, 10}, {0, 0, 20}}; // val1 = 10, val2 = 20

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocArrObjInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

struct DocArrObjArrInt : public mangrove::model<DocArrObjArrInt> {
    Arr<Obj<Arr<int>>> arr;

    template <class Archive>
    void serialize(Archive& ar) {
        ar(CEREAL_NVP(_id), CEREAL_NVP(arr));
    }

    bool operator==(const DocArrObjArrInt& other) const {
        return std::tie(arr) == std::tie(other.arr);
    }

    bsoncxx::oid getID() {
        return _id;
    }
};

TEST_CASE("nested_arr_obj_arr_int { arr: <{ val1: <1` 2> }` { val2: <3` 4> }> }", "[mangrove::model::my]") {
    mongocxx::instance::current();
    mongocxx::client conn{mongocxx::uri{}};

    auto db = conn["mangrove_model_test"];

    DocArrObjArrInt::setCollection(db["nested_arr_obj_arr_int"]);
    DocArrObjArrInt::drop();

    DocArrObjArrInt t;

    t.arr = Arr<Obj<Arr<int>>>{
        {Arr<int>{}, Arr<int>{1, 2}},
        {Arr<int>{}, Arr<int>{}, Arr<int>{3, 4}}
    };  // val1 = [1, 2], val2 = [3, 4]

    t.save();

    auto id = t.getID();
    auto query_filter = bsoncxx::builder::basic::make_document(bsoncxx::builder::basic::kvp("_id", id));
    auto find_result = DocArrObjArrInt::find_one(query_filter.view());
    REQUIRE(find_result);
    REQUIRE(*find_result == t);
}

}  // namespace nested_tests
