#ifndef DRAGONLAIR_RINGBUFFER_H
#define DRAGONLAIR_RINGBUFFER_H

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace dragonlair {

/*
Vereiste 34: 34. useful template function or class
RingBuffer<T> bewaart de laatste N elementen van een willekeurig type. Het spel gebruikt
RingBuffer<std::string> als gevechtslog: na 200 berichten overschrijft een nieuw bericht
het oudste, zodat het log nooit blijft groeien. Omdat T een template-parameter is, kan
dezelfde klasse in de unit tests met int gebruikt worden, zonder een tweede versie.
*/
template <typename T>
class RingBuffer {
public:
    static constexpr std::size_t defaultCapacity = 200;

    /*
    Vereiste 26: 26. constructor forwarding
    De default constructor stuurt door naar de constructor met een capaciteit. Het
    reserveren van geheugen en de controle op 0 staan zo maar op één plaats.
    */
    RingBuffer() : RingBuffer(defaultCapacity) {}

    /*
    Vereiste 41: 41. dynamic memory allocation (new)
    De capaciteit is pas bekend als het programma loopt (200 voor het log, 3 in een test).
    Daarom wordt de array met new[] op de heap gemaakt. Een gewone array op de stack heeft
    een grootte nodig die al bij het compileren vastligt.
    */
    explicit RingBuffer(std::size_t maximumSize)
        : capacity(checkedCapacity(maximumSize)), items(new T[capacity]) {}

    /*
    Vereiste 23: 23. at least 2 copy constructors (1/2)
    De automatische copy constructor kopieert enkel de pointer "items". Twee buffers zouden
    dan dezelfde array gebruiken en die allebei verwijderen (double free, dus een crash).
    Deze versie maakt een eigen array en kopieert elk element. De tweede copy constructor
    staat in Dungeon.
    */
    RingBuffer(const RingBuffer& other)
        : capacity(other.capacity),
          items(new T[other.capacity]),
          count(other.count),
          next(other.next),
          pushed(other.pushed) {
        try {
            for (std::size_t i = 0; i < capacity; ++i)
                items[i] = other.items[i];
        } catch (...) {
            // De destructor loopt niet als een constructor faalt: zelf opruimen.
            delete[] items;
            throw;
        }
    }

    /*
    Vereiste 28: 28. useful usage of "this" (if the code does not work without it)
    Bij "log = log" zijn this en &other hetzelfde adres: dan is er niets te doen. De operator
    moet ook het huidige object teruggeven, zodat a = b = c werkt. Dat object kan je hier
    alleen via *this bereiken, dus zonder this compileert deze functie niet.
    */
    RingBuffer& operator=(const RingBuffer& other) {
        if (this != &other) {
            RingBuffer copy(other);
            swap(copy);
        }
        return *this;
    }

    /*
    Vereiste 42: 42. dynamic memory removing (delete or kill children)
    Elke new[] uit de constructor krijgt hier zijn delete[]. Zonder deze regel lekt het
    gevechtslog geheugen telkens als de speler een nieuw spel start. Ook Qt-kinderen
    worden opgeruimd: ShopDialog::rebuildOffers() verwijdert de oude knoppen van de winkel.

    Vereiste 24: 24. at least 2 destructors (1/2)
    Deze destructor is nodig omdat RingBuffer zelf eigenaar is van ruw geheugen. De tweede
    zelfgeschreven destructor staat in OracleWorker: die stopt en joint een thread.
    */
    ~RingBuffer() {
        delete[] items;
    }

    void push(const T& item) {
        items[next] = item;
        next = (next + 1) % capacity;
        if (count < capacity)
            ++count;
        ++pushed;
    }

    // Index 0 is het oudste element dat nog bewaard is.
    const T& at(std::size_t index) const {
        if (index >= count)
            throw std::out_of_range("RingBuffer: index buiten bereik");

        return items[(next + capacity - count + index) % capacity];
    }

    std::size_t size() const { return count; }

    // Alle elementen die ooit zijn toegevoegd, ook de overschreven elementen.
    std::size_t totalPushed() const { return pushed; }

private:
    // De volgorde is belangrijk: capacity moet klaar zijn voor items wordt gemaakt.
    std::size_t capacity;
    T* items;
    std::size_t count = 0;
    std::size_t next = 0;
    std::size_t pushed = 0;

    static std::size_t checkedCapacity(std::size_t requested) {
        if (requested == 0)
            throw std::invalid_argument("RingBuffer: capaciteit moet groter dan 0 zijn");

        return requested;
    }

    void swap(RingBuffer& other) noexcept {
        std::swap(capacity, other.capacity);
        std::swap(items, other.items);
        std::swap(count, other.count);
        std::swap(next, other.next);
        std::swap(pushed, other.pushed);
    }
};

} // namespace dragonlair

#endif // DRAGONLAIR_RINGBUFFER_H
