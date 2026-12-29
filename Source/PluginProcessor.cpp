#include <JuceHeader.h>
class AfroMixProcessor : public juce::AudioProcessor {
public:
 AfroMixProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)){}
 void prepareToPlay(double,int) override {}
 void releaseResources() override {}
 bool isBusesLayoutSupported(const BusesLayout& l) const override { return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo(); }
 void processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) override {
  juce::ScopedNoDenormals noDenormals;
  for(int ch=0;ch<b.getNumChannels();++ch){
   auto* d=b.getWritePointer(ch);
   for(int i=0;i<b.getNumSamples();++i){
    float x=d[i]*1.15f;
    d[i]=std::tanh(x)*0.89f;
   }
  }
 }
 juce::AudioProcessorEditor* createEditor() override;
 bool hasEditor() const override { return true; }
 const juce::String getName() const override { return "AfroMix AI"; }
 bool acceptsMidi() const override { return false; }
 bool producesMidi() const override { return false; }
 bool isMidiEffect() const override { return false; }
 double getTailLengthSeconds() const override { return 0; }
 int getNumPrograms() override { return 1; }
 int getCurrentProgram() override { return 0; }
 void setCurrentProgram(int) override {}
 const juce::String getProgramName(int) override { return "Wassoulou"; }
 void changeProgramName(int,const juce::String&) override {}
 void getStateInformation(juce::MemoryBlock&) override {}
 void setStateInformation(const void*,int) override {}
private:
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AfroMixProcessor)
};
class AfroMixEditor : public juce::AudioProcessorEditor {
public:
 AfroMixEditor(AfroMixProcessor& p):AudioProcessorEditor(&p){ setSize(500,320); }
 void paint(juce::Graphics& g) override {
  g.fillAll(juce::Colour(0xff141414));
  g.setColour(juce::Colours::gold);
  g.setFont(32.0f);
  g.drawFittedText("AfroMix AI",getLocalBounds().removeFromTop(90),juce::Justification::centred,1);
  g.setColour(juce::Colours::white);
  g.setFont(20.0f);
  g.drawFittedText("Preset Wassoulou - Mixage AI actif",getLocalBounds(),juce::Justification::centred,1);
 }
private:
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AfroMixEditor)
};
juce::AudioProcessorEditor* AfroMixProcessor::createEditor(){ return new AfroMixEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new AfroMixProcessor(); }
