#ifndef ANDON_MODEL_REF_HPP
#define ANDON_MODEL_REF_HPP

class Model;

/**
 * One-line bridge so the network task can reach the (single) Model without
 * being threaded the pointer through TouchGFX's MVP plumbing. The Model
 * registers itself in its constructor; the KPI client pulls it.
 *
 * Handoff safety lives in Model::submitBoard/submitLinkLost (pending flags).
 */
namespace ModelRef
{
void   set(Model* m);
Model* get();
}

#endif // ANDON_MODEL_REF_HPP
